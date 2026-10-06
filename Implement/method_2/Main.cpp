#include "Pipeline.h"
int wmain(int argc, wchar_t** argv)
{
    return xray::run(argc, argv, xray::Method::Segmentation);
}
