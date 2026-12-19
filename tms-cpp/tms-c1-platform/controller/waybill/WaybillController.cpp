#include "stdafx.h"
#include "WaybillController.h"
#include "service/waybill/WaybillService.h"
#include "../ApiDeclarativeServicesHelper.h"
#include "service/waybill/WaybillCostService.h"
#include "WaybillOperateLog.h"
#include <cstdint>
#include <string>


namespace
{
	// 业务失败：NoDataJsonVO 没有带 message 的 init，直接写字段
	NoDataJsonVO::Wrapper noDataFail(const std::string& message)
	{
		auto jvo = NoDataJsonVO::createShared();
		jvo->code = RS_FAIL.getCode();
		jvo->message = message;
		return jvo;
	}
	// 参数类错误：9995
	NoDataJsonVO::Wrapper noDataParamsInvalid(const std::string& message)
	{
		auto jvo = NoDataJsonVO::createShared();
		jvo->code = RS_PARAMS_INVALID.getCode();   // 9995
		jvo->message = message;
		return jvo;
	}
	NoDataJsonVO::Wrapper noDataSuccess()
	{
		auto jvo = NoDataJsonVO::createShared();
		jvo->init(RS_SUCCESS);
		return jvo;
	}
	
	
	
	using namespace waybill_log;
	

}


// 获取运单费用
WaybillCostSummaryJsonVO::Wrapper WaybillController::execQueryWaybillCosts(
	const UInt64& waybillId, const PayloadDTO& payload)
{
	auto jvo = WaybillCostSummaryJsonVO::createShared();
	try
	{
		const uint64_t id = waybillId ? waybillId.getValue(0) : 0;
		auto data = WaybillCostService().queryCost(id, payload.getEnterpriseId());
		jvo->success(data);
	}
	catch (const std::invalid_argument& e)
	{
		OATPP_LOGE("WaybillController", "queryCost invalid: %s", e.what());
		jvo->code = RS_PARAMS_INVALID.getCode();   // 9995
		jvo->message = e.what();                   // ← 关键：把业务文案透出去
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("WaybillController", "queryCost error: %s", e.what());
		jvo->code = RS_FAIL.getCode();
		jvo->message = ZH_WORDS_GETTER("waybill.error.systemError");  // 系统异常，不暴露 SQL 细节
	}
	return jvo;
}

// 修改运单费用
WaybillCostResultJsonVO::Wrapper WaybillController::execModifyWaybillCosts(
	const WaybillCostUpdateDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = WaybillCostResultJsonVO::createShared();
	try
	{
		auto data = WaybillCostService().modifyCosts(dto, payload.getEnterpriseId());
		jvo->success(data);

		// 写操作日志（失败不影响主流程）
		if (dto && dto->waybillId)
		{
			logWaybillOperate(static_cast<int64_t>(dto->waybillId.getValue(0)), payload,
				OPERATE_TYPE_UPDATE,
				ZH_WORDS_GETTER("syslog.content.modify-fee"), "");
		}
	}
	catch (const std::invalid_argument& e)
	{
		OATPP_LOGE("WaybillController", "modifyCost invalid: %s", e.what());
		jvo->code = RS_PARAMS_INVALID.getCode();   // 9995
		jvo->message = e.what();
	}
	catch (const std::exception& e)
	{
		OATPP_LOGE("WaybillController", "modifyCost error: %s", e.what());
		jvo->code = RS_FAIL.getCode();
		jvo->message = ZH_WORDS_GETTER("waybill.error.systemError");
	}
	return jvo;
}



