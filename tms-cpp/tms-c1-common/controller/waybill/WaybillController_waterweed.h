#pragma once

#ifndef _WAYBILL_CONTROLLER_WATERWEED_H
#define _WAYBILL_CONTROLLER_WATERWEED_H

#include "domain/vo/BaseJsonVO.h"

#include "domain/query/waybill/WaybillQuery.h"
#include "domain/dto/waybill/WaybillDTO.h"
#include "domain/vo/waybill/WaybillVO.h"

// 0 定义API控制器使用宏
#include OATPP_CODEGEN_BEGIN(ApiController) //<- Begin Codegen
//定义tag
#define API_TAG ZH_WORDS_GETTER("waybill.tag")

using RequestPtr = std::shared_ptr<oatpp::web::protocol::http::incoming::Request>;

/**
 * 运单控制器
 */
class WaybillController_waterweed : public oatpp::web::server::api::ApiController // 1 继承控制器
{
	// 2 定义控制器访问入口
	API_ACCESS_DECLARE(WaybillController_waterweed);
	// 3 定义接口
public:
	//获取装卸货记录详情
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("waybill.ghr.query-one.summary"), queryOneGoodsRecord, GoodsHandleRecordDetailQuery, GoodsHandleRecordDetailJsonVO::Wrapper, API_TAG);
	//API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/waybill/goodsrecord/query-one", queryOneGoodsRecord, GoodsHandleRecordDetailQuery, executeQueryOneGoodsRecord(query, authObject->getPayload()));
	ENDPOINT(API_M_GET, "/app/common/waybill/query-load-unload-one", queryOneGoodsRecord, QUERIES(QueryParams, queryParams), REQUEST(std::shared_ptr<IncomingRequest>, request), API_HANDLER_AUTH_PARAME) {
			API_HANDLER_QUERY_PARAM(query, GoodsHandleRecordDetailQuery, queryParams); 
			API_HANDLER_RESP_VO(executeQueryOneGoodsRecord(query, request, authObject->getPayload()));
	}
	//获取装卸货记录列表
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("waybill.ghr.query-all.summary"), queryAllGoodsRecord, GoodsHandleRecordListQuery, GoodsHandleRecordListJsonVO::Wrapper, API_TAG);
	//API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/waybill/goodsrecord/query-all", queryAllGoodsRecord, GoodsHandleRecordListQuery, executeQueryAllGoodsRecord(query, authObject->getPayload()));
	ENDPOINT(API_M_GET, "/app/common/waybill/query-load-unload-all", queryAllGoodsRecord, QUERIES(QueryParams, queryParams), REQUEST(std::shared_ptr<IncomingRequest>, request), API_HANDLER_AUTH_PARAME) {
		API_HANDLER_QUERY_PARAM(query, GoodsHandleRecordListQuery, queryParams);
		API_HANDLER_RESP_VO(executeQueryAllGoodsRecord(query, request, authObject->getPayload()));
	}
	//获取运单详情
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("waybill.detail.query-one.summary"), queryOneWaybill, WaybillQuery, WaybillJsonVO::Wrapper, API_TAG);
	//API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/waybill/query-one", queryOneWaybill, WaybillQuery, executeQueryOneWaybill(query,authObject->getPayload()));
	ENDPOINT(API_M_GET, "/app/common/waybill/query-one", queryOneWaybill, QUERIES(QueryParams, queryParams), REQUEST(std::shared_ptr<IncomingRequest>, request), API_HANDLER_AUTH_PARAME) {
		API_HANDLER_QUERY_PARAM(query, WaybillQuery, queryParams);
		API_HANDLER_RESP_VO(executeQueryOneWaybill(query, request,authObject->getPayload()));
	}
private:
	//执行函数，输入查询格式（Query等），返回视图（显示）格式（JsonVO）
	//获取装卸货记录详情
	GoodsHandleRecordDetailJsonVO::Wrapper executeQueryOneGoodsRecord(const GoodsHandleRecordDetailQuery::Wrapper& recordQuery, const RequestPtr& request,const PayloadDTO& payload);
	//获取装卸货记录列表
	GoodsHandleRecordListJsonVO::Wrapper executeQueryAllGoodsRecord(const GoodsHandleRecordListQuery::Wrapper& recordListQuery, const RequestPtr& request,const PayloadDTO& payload);
	//获取运单详情
	WaybillJsonVO::Wrapper executeQueryOneWaybill(const WaybillQuery::Wrapper& waybillQuery, const RequestPtr& request, const PayloadDTO& payload);
	
};

//结束tag宏定义
#undef API_TAG

// 0 取消API控制器使用宏
#include OATPP_CODEGEN_END(ApiController) //<- End Codegen
#endif // _WAYBILL_CONTROLLER_WATERWEED_H