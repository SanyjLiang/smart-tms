#include "stdafx.h"
#include "HomeController.h"
#include "service/cg/banner/BannerService.h"
#include <stdexcept>

BannerListJsonVO::Wrapper HomeController::execQueryAllBanners(const BannerQuery::Wrapper& query)
{
    auto result = BannerListJsonVO::createShared();
    try
    {
        result->success(BannerService().listBanners(query));
    }
    // Same error grading as the C8 deployment of this endpoint
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}
