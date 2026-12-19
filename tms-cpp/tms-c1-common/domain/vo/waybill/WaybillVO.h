#pragma once
#ifndef _WAYBILL_VO_
#define _WAYBILL_VO_
//#include "../../GlobalInclude.h"
#include "../../GlobalInclude.h"
#include"../../dto/waybill/WaybillDTO.h"
#include"../../dto/waybill/useSystemlogDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

//装卸货记录列表显示JsonVO
class GoodsHandleRecordListJsonVO : public JsonVO<GoodsHandleRecordListDTO::Wrapper> {
	DTO_INIT(GoodsHandleRecordListJsonVO, JsonVO<GoodsHandleRecordListDTO::Wrapper>);
};

//装卸货记录详情显示JsonVO
class GoodsHandleRecordDetailJsonVO : public JsonVO<GoodsHandleRecordDetailDTO::Wrapper> {
	DTO_INIT(GoodsHandleRecordDetailJsonVO, JsonVO<GoodsHandleRecordDetailDTO::Wrapper>);
};

/**
 * 运单详情显示JsonVO，用于响应给客户端的Json对象
 */
class WaybillJsonVO : public JsonVO<WaybillDTO::Wrapper> {
	DTO_INIT(WaybillJsonVO, JsonVO<WaybillDTO::Wrapper>);
};


namespace useSystemlogApiJsonVO {
	//新增单据日志接口响应JsonVO
	class DataTracerLogJsonVO : public JsonVO<useSystemLogApiDTO::DataTracerLogDTO::Wrapper> {
		DTO_INIT(DataTracerLogJsonVO, JsonVO<useSystemLogApiDTO::DataTracerLogDTO::Wrapper>);
	};
	//新增单据日志接口响应JsonVO
	class OperateLogJsonVO : public JsonVO<useSystemLogApiDTO::OperateLogDTO::Wrapper> {
		DTO_INIT(OperateLogJsonVO, JsonVO<useSystemLogApiDTO::OperateLogDTO::Wrapper>);
	};
}

#include OATPP_CODEGEN_END(DTO)
#endif // !_WAYBILL_VO_