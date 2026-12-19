#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _DRIVER_CONTROLLER_H_
#define _DRIVER_CONTROLLER_H_

#include "ApiHelper.h"
#include "domain/query/driver/DriverQuery.h"
#include "domain/vo/driver/DriverNameVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("driver.tag")

class DriverController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(DriverController);

public:
    API_DEF_ENDPOINT_INFO_QUERY(
        ZH_WORDS_GETTER("driver.query.summary"),
        queryDriverNamePage,
        DriverQuery,
        DriverNamePageJsonVO::Wrapper,
        API_TAG
    );

    API_HANDLER_ENDPOINT_QUERY(
        API_M_GET,
        "/app/common/data-selection/query-driver",
        queryDriverNamePage,
        DriverQuery,
        execQueryDriverNamePage(query)
    );

private:
    DriverNamePageJsonVO::Wrapper execQueryDriverNamePage(
        const DriverQuery::Wrapper& query
    );
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DRIVER_CONTROLLER_H_