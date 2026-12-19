#pragma once
#ifndef _LMZ_DATA_SELECT_CONTROLLER_
#define _LMZ_DATA_SELECT_CONTROLLER_
#include "domain/query/lmz/DataSelectQuery.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/lmz/SelectDataVO.h"
#include OATPP_CODEGEN_BEGIN(ApiController)
#define API_TAG ZH_WORDS_GETTER("data-selection.tag")
// Data select API controller
class LmzDataSelectController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(LmzDataSelectController);
public:
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.shipper.summary"), getShipperNamePage, GetShipperNamePageJsonVO::Wrapper, API_TAG,
		API_DEF_QUERY_PARAM_BUILD(GetShipperNameQuery);
		info->description = ZH_WORDS_GETTER("data-selection.description");
		info->queryParams["pageIndex"].required = false;
		info->queryParams["pageSize"].required = false;
	);
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/data-selection/query-shipper", getShipperNamePage, GetShipperNameQuery, execGetShipperNamePage(query));
private:
	GetShipperNamePageJsonVO::Wrapper execGetShipperNamePage(const GetShipperNameQuery::Wrapper& query);
};
#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)
#endif // !_LMZ_DATA_SELECT_CONTROLLER_
