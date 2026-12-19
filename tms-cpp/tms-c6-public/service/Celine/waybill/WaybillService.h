#pragma once

#ifndef _WAYBILLSERVICE_H_
#define _WAYBILLSERVICE_H_

#include "domain/dto/Celine/waybill/WaybillLoadUnloadDTO.h"
#include "domain/vo/Celine/waybill/WaybillVO.h"
using namespace oatpp;

/**
 * 运单业务层：修改装/卸货
 * 职责：参数校验、业务规则（状态校验）、编排 DAO、DO->DTO 转换
 */
class CelineWaybillService
{
public:
	// 修改运单装/卸货信息；成功返回最新数据，任何校验失败返回 nullptr
	WaybillDTO::Wrapper modifyLoadUnload(const WaybillLoadUnloadDTO::Wrapper& dto);
};

#endif // !_WAYBILLSERVICE_H_
