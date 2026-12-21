#include "AngleModels.h"
#include <cmath>
#include <limits>

void runAngleModelTests()
{
    const auto check = [](bool value) {
        if (!value)
            throw rg::Exception(L"Angle routing regression failed.");
    };
    const std::vector<xray::AngleModel> models{
        {0, L"zero.nrpd", L""}, {20, L"twenty.nrpd", L""}, {340, L"last.nrpd", L""}};
    check(xray::selectAngleModel(models, 360) == 0);
    check(xray::selectAngleModel(models, -20) == 2);
    check(xray::selectAngleModel(models, 20.00005) == 1);
    const auto rejects = [&](const std::vector<xray::AngleModel>& selected, double angle, double periodDeg = 360.0) {
        bool rejected = false;
        try
        {
            xray::selectAngleModel(selected, angle, periodDeg);
        }
        catch (const rg::Exception&)
        {
            rejected = true;
        }
        check(rejected);
    };
    rejects(models, 10);
    rejects({}, 0);
    rejects({{0, L"a.nrpd", L""}, {360, L"b.nrpd", L""}}, 0);
    rejects(models, std::numeric_limits<double>::quiet_NaN());
    rejects(models, std::numeric_limits<double>::infinity());

    const std::vector<xray::AngleModel> phases{
        {0, L"zero.nrpd", L""}, {20, L"twenty.nrpd", L""}, {40, L"forty.nrpd", L""}};
    for (size_t view = 0; view < 18; ++view)
        check(xray::selectAngleModel(phases, 20.0 * view, 60.0) == view % 3);
    check(xray::selectAngleModel(phases, -20.0, 60.0) == 2);
    rejects({{0, L"a.nrpd", L""}, {60, L"b.nrpd", L""}}, 180, 60.0);
}
