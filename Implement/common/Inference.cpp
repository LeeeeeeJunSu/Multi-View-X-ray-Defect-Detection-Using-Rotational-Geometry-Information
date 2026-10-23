#include "Inference.h"
#include "ImageInput.h"
#include <algorithm>
#include <cmath>
#include <RigelCore/RgFilePath.h>
#include <RigelCore/RgGeometricOperations.hpp>
#include <RigelImageProcessing/RigelImageProcessing.h>
#include <RigelImageProcessing/RgImageLinearRemap.h>
#include <RigelImageProcessing/RgImageResize.h>

namespace xray
{
namespace
{
struct Polygon
{
    std::vector<RgPoint2f> contour;
    std::vector<std::vector<RgPoint2f>> holes;
};

void checkStatus(nrt::Status status, const wchar_t* operation)
{
    if (status != nrt::STATUS_SUCCESS)
        throw rg::Exception(rg::format(L"%ls (NeuroR status %d).", operation, static_cast<int>(status)).c_str());
}

std::vector<RgPoint2f> convertPoints(const nrt::Points& points)
{
    std::vector<RgPoint2f> result;
    for (int i = 0; i < static_cast<int>(points.get_count()); ++i)
        result.push_back(rgPoint2f(static_cast<float>(points.get(i).x), static_cast<float>(points.get(i).y)));
    return result;
}

bool contains(const std::vector<RgPoint2f>& polygon, const RgPoint2f& point)
{
    if (polygon.size() == 1)
        return polygon[0] == point;
    if (polygon.size() < 3)
    {
        return polygon.size() == 2 &&
               rg::distanceSquared(point, rg::LineSegment<float, 2>(polygon[0], polygon[1])) < 0.01f;
    }
    if (rg::pointInPolygon(polygon.data(), static_cast<unsigned int>(polygon.size()), point))
        return true;
    for (std::size_t i = 0; i < polygon.size(); ++i)
        if (rg::distanceSquared(point, rg::LineSegment<float, 2>(polygon[i], polygon[(i + 1) % polygon.size()])) <
            0.01f)
            return true;
    return false;
}
// CAM is a vendor-coloured visualization, not a calibrated probability map.
RgImage2fPtr camToScoreMap(const unsigned char* bgr, unsigned int width, unsigned int height, float scoreWeight)
{
    if (!bgr || width == 0 || height == 0 || !std::isfinite(scoreWeight) || scoreWeight < 0 || scoreWeight > 1)
        throw rg::Exception(L"Invalid CAM buffer or score weight.");
    auto result = RgImage2f::New(RgMemHost, rgSize2u(width, height));
    float* output = result->getDataPtr();
    const auto count = static_cast<std::size_t>(width) * height;
    for (std::size_t i = 0; i < count; ++i)
    {
        const float blue = bgr[i * 3] / 255.0f;
        const float green = bgr[i * 3 + 1] / 255.0f;
        const float red = bgr[i * 3 + 2] / 255.0f;
        const float maximum = std::max({red, green, blue});
        const float delta = maximum - std::min({red, green, blue});
        float intensity = maximum;
        if (delta > 0)
        {
            float hue = maximum == red     ? 60.0f * ((green - blue) / delta)
                        : maximum == green ? 60.0f * (2.0f + (blue - red) / delta)
                                           : 60.0f * (4.0f + (red - green) / delta);
            if (hue < 0)
                hue += 360;
            intensity = std::clamp(1.0f - hue / 240.0f, 0.0f, 1.0f);
        }
        output[i] = intensity * scoreWeight;
    }
    return result;
}

RgImage2fPtr polygonsToMask(unsigned int width, unsigned int height, const std::vector<Polygon>& polygons)
{
    auto mask = RgImage2f::New(RgMemHost, rgSize2u(width, height));
    for (const auto& polygon : polygons)
    {
        if (polygon.contour.empty())
            continue;
        float minX = polygon.contour[0][0], maxX = minX;
        float minY = polygon.contour[0][1], maxY = minY;
        for (const auto& point : polygon.contour)
        {
            minX = std::min(minX, point[0]);
            maxX = std::max(maxX, point[0]);
            minY = std::min(minY, point[1]);
            maxY = std::max(maxY, point[1]);
        }
        const int firstX = std::max(0, static_cast<int>(std::floor(minX)));
        const int firstY = std::max(0, static_cast<int>(std::floor(minY)));
        const int lastX = std::min(static_cast<int>(width) - 1, static_cast<int>(std::ceil(maxX)));
        const int lastY = std::min(static_cast<int>(height) - 1, static_cast<int>(std::ceil(maxY)));
        for (int y = firstY; y <= lastY; ++y)
            for (int x = firstX; x <= lastX; ++x)
            {
                const auto point = rgPoint2f(static_cast<float>(x), static_cast<float>(y));
                if (!contains(polygon.contour, point))
                    continue;
                bool hole = false;
                for (const auto& inner : polygon.holes)
                    hole = hole || contains(inner, point);
                // Union complete objects; a hole in one object cannot erase another.
                if (!hole)
                    mask->getDataPtr()[static_cast<std::size_t>(y) * width + x] = 1.0f;
            }
    }
    return mask;
}
} // namespace

Inference::Inference(const Config& config, Method method) : m_config(config), m_method(method)
{
    const auto extension = rg::makeLower(rg::FilePath::getFileExt(config.modelPath));
    if (extension == L"net" || extension == L".net")
    {
        const auto flags = method == Method::Anomaly
                               ? static_cast<nrt::ModelV2::ModelIOFlag>(nrt::ModelV2::MODELIO_IN_IMAGE |
                                                                        nrt::ModelV2::MODELIO_OUT_CAM |
                                                                        nrt::ModelV2::MODELIO_OUT_ANOMALY_SCORE)
                               : nrt::ModelV2::MODELIO_DEFAULT;
        m_predictor = std::make_unique<nrt::PredictorV2>(config.modelPath.c_str(), flags, config.neuroDevice, 1, false,
                                                         true, nrt::DEVICE_CUDA_GPU);
    }
    else
        m_predictor = std::make_unique<nrt::PredictorV2>(config.neuroDevice, config.modelPath.c_str(), true);
    checkStatus(m_predictor->get_status(), L"Cannot load trained NeuroR model/predictor");
    if (m_predictor->get_batch_size() != 1)
        throw rg::Exception(L"Export the .nrpd predictor with batch size 1.");
    const auto modelType = m_predictor->get_model_type();
    if (method == Method::Anomaly && modelType != nrt::ANOMALY_CLASSIFICATION)
        throw rg::Exception(
            L"Method 1 requires an Anomaly Classification predictor with CAM and anomaly score outputs.");
    if (method == Method::Segmentation && modelType != nrt::SEGMENTATION)
        throw rg::Exception(L"Method 2 requires a Segmentation predictor.");
    for (int classId : config.defectClasses)
        if (classId >= m_predictor->get_num_classes())
            throw rg::Exception(L"A defect_class_id exceeds the model's class count.");
}

void Inference::savePredictor(const rg::String& path)
{
    checkStatus(m_predictor->save_predictor(path.c_str()), L"Cannot save trained .nrpd predictor");
}

RgImage2fPtr Inference::predict(RgImage2f* image, double& inferenceMs, float& imageScore)
{
    const auto gray = prepareInputImage(image, m_config)->download();
    std::vector<unsigned char> packed(gray.size() * static_cast<std::size_t>(m_config.inputChannels));
    for (std::size_t i = 0; i < gray.size(); ++i)
        for (int channel = 0; channel < m_config.inputChannels; ++channel)
            packed[i * m_config.inputChannels + channel] = gray[i];
    nrt::InputV2 input(
        packed.data(),
        nrt::Shape(static_cast<int>(image->Size[1]), static_cast<int>(image->Size[0]), m_config.inputChannels),
        nrt::DTYPE_UINT8);
    rg::Stopwatch timer(true);
    auto prediction = m_predictor->predict(input);
    inferenceMs = timer.getElapsedMilliSeconds();
    checkStatus(prediction.get_status(), L"NeuroR inference failed");
    imageScore = -1;
    if (m_method == Method::Anomaly)
    {
        if (prediction.cams.get_count() != 1 || prediction.probs.get_count() < 1)
            throw rg::Exception(L"Predictor must export MODELIO_OUT_CAM and MODELIO_OUT_ANOMALY_SCORE.");
        imageScore = prediction.probs.get(0, 0);
        if (!std::isfinite(imageScore))
            throw rg::Exception(L"Invalid anomaly score.");
        const auto& cam = prediction.cams.get(0);
        const int width = cam.get_width(), height = cam.get_height();
        if (width <= 0 || height <= 0 || !cam.get_data_ptr() ||
            cam.get_byte_size() != static_cast<nrt::UInt64>(width) * height * 3)
            throw rg::Exception(L"Expected a three-channel BGR CAM.");
        const float weight =
            m_config.weightCamByScore ? std::clamp(imageScore / m_config.anomalyScoreMax, 0.0f, 1.0f) : 1.0f;
        auto scalar = camToScoreMap(static_cast<const unsigned char*>(cam.get_data_ptr()),
                                    static_cast<unsigned int>(width), static_cast<unsigned int>(height), weight);
        auto fullSize = image->createNew();
        rgImageResize(scalar.get(), fullSize.get());
        return fullSize;
    }
    std::vector<Polygon> polygons;
    for (int i = 0; i < static_cast<int>(prediction.blobs.get_count()); ++i)
    {
        auto blob = prediction.blobs.get(i);
        if (blob.batch_idx != 0 || std::find(m_config.defectClasses.begin(), m_config.defectClasses.end(),
                                             blob.class_idx) == m_config.defectClasses.end())
            continue;
        Polygon polygon;
        polygon.contour = convertPoints(blob.get_contour());
        const auto holes = blob.get_holes();
        for (int j = 0; j < static_cast<int>(holes.get_count()); ++j)
            polygon.holes.push_back(convertPoints(holes.get(j)));
        polygons.push_back(std::move(polygon));
    }
    auto result = image->createNew();
    result->upload(polygonsToMask(image->Size[0], image->Size[1], polygons)->getDataPtr());
    return result;
}
} // namespace xray
