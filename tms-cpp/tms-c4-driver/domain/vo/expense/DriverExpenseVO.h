#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/19 22:38:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

	  https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef _DRIVER_EXPENSE_VO_H_
#define _DRIVER_EXPENSE_VO_H_

#include "../../GlobalInclude.h"
#include "domain/vo/BaseJsonVO.h"
#include "../../dto/expense/DriverExpenseDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * AdvanceDetailVO: 出车款详情显示视图对象
 */
class AdvanceDetailVO : public oatpp::DTO
{
	DTO_INIT(AdvanceDetailVO, DTO);

	/* 出车款主键ID */
	DTO_FIELD(UInt64, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.advance-id");
	}

	/* 运单ID */
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.waybill-id");
	}

	/* 车辆ID */
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.vehicle-id");
	}

	/* 借款金额 */
	DTO_FIELD(Float64, amount);
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.amount");
	}

	/* 附件图片 */
	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.attachment");
	}

	/* 申请备注 */
	DTO_FIELD(String, remark);
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.remark");
	}

	/* 审核状态: 10-待审核, 20-待打款, 30-已打款, 40-已驳回 */
	DTO_FIELD(Int32, auditStatus);
	DTO_FIELD_INFO(auditStatus) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.audit-status");
	}

	/* 审核备注/驳回原因 */
	DTO_FIELD(String, auditRemark);
	DTO_FIELD_INFO(auditRemark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.audit-remark");
	}

	/* 申请创建时间 */
	DTO_FIELD(String, createTime);
	DTO_FIELD_INFO(createTime) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.create-time");
	}
};

/**
 * UreaExpenseDetailVO: 尿素支出详情显示视图对象
 */
class UreaExpenseDetailVO : public oatpp::DTO
{
	DTO_INIT(UreaExpenseDetailVO, DTO);

	/* 尿素支出主键ID */
	DTO_FIELD(UInt64, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.urea-id");
	}

	/* 运单ID */
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.waybill-id");
	}

	/* 车辆ID */
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.vehicle-id");
	}

	/* 支付方式: 1-现金, 2-油卡 */
	DTO_FIELD(Int32, payMode);
	DTO_FIELD_INFO(payMode) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.pay-mode");
	}

	/* 油卡ID */
	DTO_FIELD(UInt64, oilCardId);
	DTO_FIELD_INFO(oilCardId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.oil-card-id");
	}

	/* 支出金额 */
	DTO_FIELD(Float64, amount);
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.amount");
	}

	/* 加注升数 */
	DTO_FIELD(Float64, volume);
	DTO_FIELD_INFO(volume) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.urea-volume");
	}

	/* 单价 */
	DTO_FIELD(Float64, unitPrice);
	DTO_FIELD_INFO(unitPrice) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.unit-price");
	}

	/* 附件凭证 */
	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.attachment");
	}

	/* 备注说明 */
	DTO_FIELD(String, remark);
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.remark");
	}

	/* 审核状态 */
	DTO_FIELD(Int32, auditStatus);
	DTO_FIELD_INFO(auditStatus) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.audit-status");
	}

	/* 审核备注 */
	DTO_FIELD(String, auditRemark);
	DTO_FIELD_INFO(auditRemark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.audit-remark");
	}

	/* 创建时间 */
	DTO_FIELD(String, createTime);
	DTO_FIELD_INFO(createTime) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.create-time");
	}
};

/**
 * 出车款详情 Json 包装对象
 */
class AdvanceDetailJsonVO : public JsonVO<AdvanceDetailVO::Wrapper>
{
	DTO_INIT(AdvanceDetailJsonVO, JsonVO<AdvanceDetailVO::Wrapper>);
};

/**
 * 尿素费用详情 Json 包装对象
 */
class UreaExpenseDetailJsonVO : public JsonVO<UreaExpenseDetailVO::Wrapper>
{
	DTO_INIT(UreaExpenseDetailJsonVO, JsonVO<UreaExpenseDetailVO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_EXPENSE_VO_H_
