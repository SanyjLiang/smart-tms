#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4 team
 @Date: 2026/11/18
*/
#ifndef _OWNER_CONTROLLER_H_
#define _OWNER_CONTROLLER_H_

#include "ApiHelper.h"
#include "domain/query/owner/OwnerQuery.h"
#include "domain/vo/owner/OwnerNameVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("owner.tag")

class OwnerController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(OwnerController);

public:
    API_DEF_ENDPOINT_INFO_QUERY(
        ZH_WORDS_GETTER("owner.query.summary"),
        queryOwnerNamePage,
        OwnerQuery,
        OwnerNamePageJsonVO::Wrapper,
        API_TAG
    );

    API_HANDLER_ENDPOINT_QUERY(
        API_M_GET,
        "/app/common/data-selection/query-shipper",
        queryOwnerNamePage,
        OwnerQuery,
        execQueryOwnerNamePage(query)
    );

private:
    OwnerNamePageJsonVO::Wrapper execQueryOwnerNamePage(
        const OwnerQuery::Wrapper& query
    );
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_OWNER_CONTROLLER_H_