#include "stdafx.h"
#include "WaybillController_waterweed.h"
#include"../../service/waybill/waybilldetail/WaybillDetailService.h"
#include"../../service/waybill/goodshandle/GoodsHandleService.h"

#include "../ApiDeclarativeServicesHelper.h"

//调用声明式函数，新增单据日志，新增操作日志
void addSysLog(const useSystemLogApiDTO::DataTracerDTO::Wrapper& tracerDto, const useSystemLogApiDTO::OperatorLogAddDTO::Wrapper& logAddDto, const PayloadDTO& payload);
//获取装卸货记录详情
GoodsHandleRecordDetailJsonVO::Wrapper WaybillController_waterweed::executeQueryOneGoodsRecord(const GoodsHandleRecordDetailQuery::Wrapper& recordQuery, const RequestPtr& request, const PayloadDTO& payload)
{
	// 定义返回数据对象
	auto jvo = GoodsHandleRecordDetailJsonVO::createShared();

	// 参数校验
	std::string errmsg = recordQuery->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, ResultStatus(errmsg, 9995));
		//jvo->init(errmsg, RS_PARAMS_INVALID);
		return jvo;
	}
	// 查询数据
	auto result = HandleRecordDetailService().getDetail(recordQuery);
	jvo->success(result);
	//调用声明式函数，新增单据日志，新增操作日志
	if (result) {
		// 构造要发送的日志数据
		auto tracerDto = useSystemLogApiDTO::DataTracerDTO::createShared();
		tracerDto->businessId = oatpp::Int64(static_cast<int64_t>(recordQuery->voucherId.getValue(0)));
		tracerDto->businessType = 6;
		tracerDto->businessTypeDesc = ZH_WORDS_GETTER("waybill.detail.tag");//运单
		tracerDto->operateType = 4; // 查询（审核）
		tracerDto->operateTypeDesc = ZH_WORDS_GETTER("waybill.detail.operateType.type4");//审核
		tracerDto->operateContent = ZH_WORDS_GETTER("waybill.ghr.query-one.summary");//获取装卸货详情

		tracerDto->operatorId = std::stoll(payload.getId()); // PayloadDTO 的 id 是 string，转为 Int64
		auto adadad = tracerDto->operatorId;
		tracerDto->operatorName = payload.getUsername();
		tracerDto->operatorType = payload.getUserType();
		tracerDto->operatorTypeDesc = payload.getUserTypeDesc();

		// 构造要发送的日志数据
		auto logAddDto = useSystemLogApiDTO::OperatorLogAddDTO::createShared();
		logAddDto->operateUserId = std::stoll(payload.getId()); // PayloadDTO 的 id 是 string，转为 Int64
		logAddDto->operateUserName = payload.getUsername();
		logAddDto->enterpriseId = payload.getEnterpriseId();  // PayloadDTO 直接提供了 int64_t
		logAddDto->module = ZH_WORDS_GETTER("waybill.detail.tag");//运单
		const auto& resq = request->getStartingLine();
		logAddDto->url = resq.path.toString().getValue("");//.getValue("") 的作用是：如果字符串有值，就返回它的值；如果指针是 nullptr（空），就返回你传入的默认值 ""（空字符串）。
		logAddDto->successFlag = 1;
		logAddDto->method = resq.method.toString().getValue("");


		addSysLog(tracerDto, logAddDto, payload);
	}
	

	return jvo;
}
//获取装卸货记录列表
GoodsHandleRecordListJsonVO::Wrapper WaybillController_waterweed::executeQueryAllGoodsRecord(const GoodsHandleRecordListQuery::Wrapper& recordListQuery, const RequestPtr& request, const PayloadDTO& payload)
{
	auto jvo = GoodsHandleRecordListJsonVO::createShared();

	// 参数校验
	std::string errmsg = recordListQuery->validate();
	if (errmsg != "")
	{
		//jvo->init(errmsg, RS_PARAMS_INVALID);
		jvo->init(nullptr, ResultStatus(errmsg, 9995));
		
		return jvo;
	}
	// 查询数据
	auto result = HandleRecordListService().getList(recordListQuery);
	jvo->success(result);

	//调用声明式函数，新增单据日志，新增操作日志
	if (result) {
		// 构造要发送的日志数据
		auto tracerDto = useSystemLogApiDTO::DataTracerDTO::createShared();
		tracerDto->businessId = oatpp::Int64(static_cast<int64_t>(recordListQuery->waybillId.getValue(0)));
		tracerDto->businessType = 6;
		tracerDto->businessTypeDesc = ZH_WORDS_GETTER("waybill.detail.tag");//运单
		tracerDto->operateType = 4; // 查询（审核）
		tracerDto->operateTypeDesc = ZH_WORDS_GETTER("waybill.detail.operateType.type4");//审核
		tracerDto->operateContent = ZH_WORDS_GETTER("waybill.ghr.query-all.summary");//获取装卸货记录

		tracerDto->operatorId = std::stoll(payload.getId()); // PayloadDTO 的 id 是 string，转为 Int64
		tracerDto->operatorName = payload.getUsername();
		tracerDto->operatorType = payload.getUserType();
		tracerDto->operatorTypeDesc = payload.getUserTypeDesc();

		// 构造要发送的日志数据
		auto logAddDto = useSystemLogApiDTO::OperatorLogAddDTO::createShared();
		logAddDto->operateUserId = std::stoll(payload.getId()); // PayloadDTO 的 id 是 string，转为 Int64
		logAddDto->operateUserName = payload.getUsername();
		logAddDto->enterpriseId = payload.getEnterpriseId();  // PayloadDTO 直接提供了 int64_t
		logAddDto->module = ZH_WORDS_GETTER("waybill.detail.tag");//运单
		const auto& resq = request->getStartingLine();
		logAddDto->url = resq.path.toString().getValue("");//.getValue("") 的作用是：如果字符串有值，就返回它的值；如果指针是 nullptr（空），就返回你传入的默认值 ""（空字符串）。
		logAddDto->successFlag = 1;
		logAddDto->method = resq.method.toString().getValue("");


		addSysLog(tracerDto, logAddDto, payload);
	}

	return jvo;

}
//获取运单详情
WaybillJsonVO::Wrapper WaybillController_waterweed::executeQueryOneWaybill(const WaybillQuery::Wrapper& waybillQuery, const RequestPtr& request, const PayloadDTO& payload)
{
	auto jvo = WaybillJsonVO::createShared();

	// 参数校验
	std::string errmsg = waybillQuery->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, ResultStatus(errmsg, 9995));
		return jvo;
	}
	// 查询数据
	auto result = WaybillDetailService().getDetail(waybillQuery);
	jvo->success(result);


	
	//调用声明式函数，新增单据日志，新增操作日志
	if (result) {
		// 构造要发送的日志数据
		auto tracerDto = useSystemLogApiDTO::DataTracerDTO::createShared();
		tracerDto->businessId = oatpp::Int64(static_cast<int64_t>(waybillQuery->waybillId.getValue(0)));
		tracerDto->businessType = 6;
		tracerDto->businessTypeDesc = ZH_WORDS_GETTER("waybill.detail.tag");//运单
		tracerDto->operateType = 4; // 查询（审核）
		tracerDto->operateTypeDesc = ZH_WORDS_GETTER("waybill.detail.operateType.type4");//审核
		tracerDto->operateContent = ZH_WORDS_GETTER("waybill.detail.query-one.summary");//获取运单详情
		
		tracerDto->operatorId = std::stoll(payload.getId()); // PayloadDTO 的 id 是 string，转为 Int64
		tracerDto->operatorName = payload.getUsername();
		tracerDto->operatorType = payload.getUserType();
		tracerDto->operatorTypeDesc = payload.getUserTypeDesc();

		// 构造要发送的日志数据
		auto logAddDto = useSystemLogApiDTO::OperatorLogAddDTO::createShared();
		logAddDto->operateUserId = std::stoll(payload.getId()); // PayloadDTO 的 id 是 string，转为 Int64
		logAddDto->operateUserName = payload.getUsername();
		logAddDto->enterpriseId = payload.getEnterpriseId();  // PayloadDTO 直接提供了 int64_t
		logAddDto->module = ZH_WORDS_GETTER("waybill.detail.tag");//运单
		const auto& resq = request->getStartingLine();
		logAddDto->url = resq.path.toString().getValue("");//.getValue("") 的作用是：如果字符串有值，就返回它的值；如果指针是 nullptr（空），就返回你传入的默认值 ""（空字符串）。
		logAddDto->successFlag = 1;
		logAddDto->method = resq.method.toString().getValue("");


		addSysLog(tracerDto, logAddDto,payload);
	}


	return jvo;
	//return {};
}
void addSysLog(const useSystemLogApiDTO::DataTracerDTO::Wrapper& tracerDto,const useSystemLogApiDTO::OperatorLogAddDTO::Wrapper& logAddDto, const PayloadDTO& payload)
{
	// 构建凭证
	std::string token = PayloadDTO::getTokenPrefix() + payload.getToken();

	
	//实例化api客户端对象
	API_CLIENT_CREATE(ac, om, useSystemlogAPI::SyslogApiClient, "syslog-api");

	//新增单据日志
	

	try {
		// 发起远程调用
		auto response = ac->addDataTracerLog(token, tracerDto);
		
		//检查响应状态
		if (response->getStatusCode() != 200) {
			OATPP_LOGE("DataTracerLogService", "Failed to add datatracerlog, status: %d", response->getStatusCode());
		}
		else
		{
			std::cout << "success add bill log" << std::endl;
		}
	}
	catch (const std::exception& e) {
		// 记录异常，但不应影响主流程的返回
		OATPP_LOGE("DataTracerLogService", "Exception when calling datatracerlog service: %s", e.what());
	}

	

	try {
		// 发起远程调用
		auto response = ac->addOperateLog(token, logAddDto);
		//检查响应状态
		if (response->getStatusCode() != 200) {
			OATPP_LOGE("OperateLogService", "Failed to add operatelog, status: %d", response->getStatusCode());
		}
		else
		{
			std::cout << "success add operate log" << std::endl;
		}
	}
	catch (const std::exception& e) {
		// 记录异常，但不应影响主流程的返回
		OATPP_LOGE("OperateLogService", "Exception when calling operatelog service: %s", e.what());
	}
}

