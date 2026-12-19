#ifndef _WAYBILLLISTCONTROLLER_H_
#define _WAYBILLLISTCONTROLLER_H_

#include "domain/query/waybill/WaybillListQuery.h"
#include "domain/dto/PayloadDTO.h"
#include "domain/vo/waybill/WaybillPageVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

// 本控制器所有接口的Swagger标签
#define API_TAG ZH_WORDS_GETTER("waybill.tag")

/**
 * 获取运单列表（条件+分页）控制器。
 * 独立成类，避免多名组员同时修改WaybillController产生合并冲突。
 */
class WaybillListController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(WaybillListController);
public:
	// 接口信息定义
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("waybill.query-all.summary"),
		queryAllWaybill, WaybillListQuery, WaybillPageJsonVO::Wrapper, API_TAG);
	// 接口绑定
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/platform/waybill/query-all", queryAllWaybill,
		WaybillListQuery, executeQueryAll(query, authObject->getPayload()));
private:
	// 执行运单列表查询，返回分页结果
	WaybillPageJsonVO::Wrapper executeQueryAll(const WaybillListQuery::Wrapper& query, const PayloadDTO& payload);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILLLISTCONTROLLER_H_
