#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: c4-group
 @Date: 2026/11/19 22:30:00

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
#ifndef _DRIVER_EXPENSE_DTO_
#define _DRIVER_EXPENSE_DTO_

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * ApplyAdvanceDTO: 申请出车款数据传输对象
 */
class ApplyAdvanceDTO : public oatpp::DTO
{
	DTO_INIT(ApplyAdvanceDTO, DTO);

	/* 关联运单ID（选填） */
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.waybill-id");
	}

	/* 车辆ID（必填） */
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.vehicle-id");
	}

	/* 申请借款金额（必填，大于0） */
	DTO_FIELD(Float64, amount);
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.amount");
	}

	/* 凭证附件（选填） */
	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.attachment");
	}

	/* 申请事由与备注说明（选填） */
	DTO_FIELD(String, remark);
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.remark");
	}

public:
	/**
	 * 入参业务有效性自校验
	 */
	std::string validate() const
	{
		if (!vehicleId || vehicleId.getValue(0) == 0) {
			return "vehicleId is required and must be greater than 0";
		}
		if (!amount || amount.getValue(0.0) <= 0.0) {
			return "amount is required and must be greater than 0";
		}
		if (remark && remark.getValue("").length() > 200) {
			return "remark length cannot exceed 200 characters";
		}
		return "";
	}
};

/**
 * ModifyAdvanceDTO: 编辑出车款数据传输对象
 */
class ModifyAdvanceDTO : public oatpp::DTO
{
	DTO_INIT(ModifyAdvanceDTO, DTO);

	/* 出车款记录主键ID（必填） */
	DTO_FIELD(UInt64, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.advance-id");
	}

	/* 关联运单ID（选填） */
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.waybill-id");
	}

	/* 车辆ID（必填） */
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.vehicle-id");
	}

	/* 申请借款金额（必填，大于0） */
	DTO_FIELD(Float64, amount);
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.amount");
	}

	/* 凭证附件（选填） */
	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.attachment");
	}

	/* 申请事由与修改备注（选填） */
	DTO_FIELD(String, remark);
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.remark");
	}

public:
	/**
	 * 入参业务有效性自校验
	 */
	std::string validate() const
	{
		if (!id || id.getValue(0) == 0) {
			return "id is required and must be greater than 0";
		}
		if (!vehicleId || vehicleId.getValue(0) == 0) {
			return "vehicleId is required and must be greater than 0";
		}
		if (!amount || amount.getValue(0.0) <= 0.0) {
			return "amount is required and must be greater than 0";
		}
		if (remark && remark.getValue("").length() > 200) {
			return "remark length cannot exceed 200 characters";
		}
		return "";
	}
};

/**
 * ModifyUreaExpenseDTO: 编辑尿素费用数据传输对象
 */
class ModifyUreaExpenseDTO : public oatpp::DTO
{
	DTO_INIT(ModifyUreaExpenseDTO, DTO);

	/* 尿素支出记录主键ID（必填） */
	DTO_FIELD(UInt64, id);
	DTO_FIELD_INFO(id) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.urea-id");
	}

	/* 关联运单ID（选填） */
	DTO_FIELD(UInt64, waybillId);
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.waybill-id");
	}

	/* 车辆ID（必填） */
	DTO_FIELD(UInt64, vehicleId);
	DTO_FIELD_INFO(vehicleId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.vehicle-id");
	}

	/* 支付方式：1-现金，2-油卡（必填） */
	DTO_FIELD(Int32, payMode);
	DTO_FIELD_INFO(payMode) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.pay-mode");
	}

	/* 油卡ID（当 payMode=2 时必填） */
	DTO_FIELD(UInt64, oilCardId);
	DTO_FIELD_INFO(oilCardId) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.oil-card-id");
	}

	/* 支出总金额（必填，大于0） */
	DTO_FIELD(Float64, amount);
	DTO_FIELD_INFO(amount) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.amount");
	}

	/* 尿素加注升数（大于0） */
	DTO_FIELD(Float64, volume);
	DTO_FIELD_INFO(volume) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.urea-volume");
	}

	/* 尿素单价（元/升） */
	DTO_FIELD(Float64, unitPrice);
	DTO_FIELD_INFO(unitPrice) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.unit-price");
	}

	/* 发票/加注小票凭证（选填） */
	DTO_FIELD(String, attachment);
	DTO_FIELD_INFO(attachment) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.attachment");
	}

	/* 备注说明（选填） */
	DTO_FIELD(String, remark);
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("driver-expense.field.remark");
	}

public:
	/**
	 * 入参业务有效性自校验
	 */
	std::string validate() const
	{
		if (!id || id.getValue(0) == 0) {
			return "id is required and must be greater than 0";
		}
		if (!vehicleId || vehicleId.getValue(0) == 0) {
			return "vehicleId is required and must be greater than 0";
		}
		if (!payMode || (payMode.getValue(0) != 1 && payMode.getValue(0) != 2)) {
			return "payMode must be 1 (Cash) or 2 (OilCard)";
		}
		if (payMode.getValue(0) == 2 && (!oilCardId || oilCardId.getValue(0) == 0)) {
			return "oilCardId is required when payMode is OilCard (2)";
		}
		if (!amount || amount.getValue(0.0) <= 0.0) {
			return "amount is required and must be greater than 0";
		}
		if (volume && volume.getValue(0.0) < 0.0) {
			return "volume must be positive if provided";
		}
		if (unitPrice && unitPrice.getValue(0.0) < 0.0) {
			return "unitPrice must be positive if provided";
		}
		if (remark && remark.getValue("").length() > 200) {
			return "remark length cannot exceed 200 characters";
		}
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_DRIVER_EXPENSE_DTO_
