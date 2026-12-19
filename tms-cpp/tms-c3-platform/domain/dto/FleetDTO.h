#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/18 16:17:41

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
#ifndef _FLEET_DTO_
#define _FLEET_DTO_

#include "../GlobalInclude.h"
#include "domain/dto/PayloadDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Vehicle add data transfer object
 */
class VehicleAddDTO : public oatpp::DTO
{
	DTO_INIT(VehicleAddDTO, DTO);
	// Fleet id
	API_DTO_FIELD_DEFAULT(UInt64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"));
	// Vehicle id
	API_DTO_FIELD_DEFAULT(UInt64, vehicleId, ZH_WORDS_GETTER("fleet.field.vehicleId"));

	// Associates a PayloadDTO object
	CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);
public:
	// Validate the data
	std::string validate()
	{
		if (!fleetId || fleetId.getValue(0) == 0)
			return "fleetId invalidate.";
		if (!vehicleId || vehicleId.getValue(0) == 0)
			return "vehicleId invalidate.";
		return "";
	}
};

/**
 * Vehicle data transfer object (used when removing a vehicle)
 */
class VehicleDTO : public VehicleAddDTO
{
	DTO_INIT(VehicleDTO, VehicleAddDTO);
	// Relation id
	API_DTO_FIELD_DEFAULT(UInt64, itemId, ZH_WORDS_GETTER("fleet.field.itemId"));
};

/**
 * Driver list data transfer object
 */
class DriverListDTO : public oatpp::DTO
{
	DTO_INIT(DriverListDTO, DTO);
	// Driver id
	API_DTO_FIELD_DEFAULT(UInt64, driverId, ZH_WORDS_GETTER("fleet.field.driverId"));
	// Driver name
	API_DTO_FIELD_DEFAULT(String, driverName, ZH_WORDS_GETTER("fleet.field.driverName"));
	// Telephone
	API_DTO_FIELD_DEFAULT(String, telephone, ZH_WORDS_GETTER("fleet.field.telephone"));
	// Approved vehicle class
	API_DTO_FIELD_DEFAULT(String, vehicleClass, ZH_WORDS_GETTER("fleet.field.vehicleClass"));
};

/**
 * Driver page data transfer object
 */
class DriverPageDTO : public PageDTO<DriverListDTO::Wrapper>
{
	DTO_INIT(DriverPageDTO, PageDTO<DriverListDTO::Wrapper>);
};

/**
 * Fleet delete data transfer object
 */
class FleetDeleteDTO : public oatpp::DTO
{
	DTO_INIT(FleetDeleteDTO, DTO);
	// Unique identifier
	API_DTO_FIELD_REQUIRE(UInt64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"), true);
	// Associates a PayloadDTO object
	CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);
public:
	// Validate the data
	std::string validate()
	{
		if (!fleetId)
			return "fleetId invalidate";
		return "";
	}
};

/**
 * Fleet audit data transfer object
 */
class FleetAuditDTO : public FleetDeleteDTO
{
	DTO_INIT(FleetAuditDTO, FleetDeleteDTO);
	// Audit status
	API_DTO_FIELD_DEFAULT(UInt8, auditStatus, ZH_WORDS_GETTER("fleet.field.auditStatus"));
	// Audit remark (optional)
	API_DTO_FIELD_DEFAULT(String, auditRemark, ZH_WORDS_GETTER("fleet.field.auditRemark"));
public:
	// Validate the data
	std::string validate()
	{
		// 1. Reuse the fleetId check from FleetDeleteDTO
		std::string errmsg = FleetDeleteDTO::validate();
		if (!errmsg.empty())
			return errmsg;

		// 2. AuditStatus checks
		if (!auditStatus || (auditStatus != 2 && auditStatus != 3))
			return "auditStatus invalidate";

		return "";
	}
};

/**
 * Fleet vehicle list data transfer object
 */
class FleetVehicleListDTO : public oatpp::DTO
{
	DTO_INIT(FleetVehicleListDTO, DTO);
	// Vehicle number
	API_DTO_FIELD_DEFAULT(String, vehicleNumber, ZH_WORDS_GETTER("vehicle.field.vehicleNumber"));
	// Vehicle type
	API_DTO_FIELD_DEFAULT(String, vehicleType, ZH_WORDS_GETTER("vehicle.field.vehicleType"));
};

/**
 * Fleet vehicle data transfer object
 */
class FleetVehicleDTO : public oatpp::DTO
{
	DTO_INIT(FleetVehicleDTO, DTO);
	API_DTO_FIELD_DEFAULT(oatpp::List<FleetVehicleListDTO::Wrapper>, fleetVehicles, ZH_WORDS_GETTER("fleet.field.fleetVehicles"));
public:
	FleetVehicleDTO()
	{
		// API_DTO_FIELD_DEFAULT leaves fleetVehicles null(its m_ptr is nullptr).
		// createShared() creates an empty list(for m_ptr to point to) so push_back() is safe.
		this->fleetVehicles =
			oatpp::List<FleetVehicleListDTO::Wrapper>::createShared();
	}
	void addData(FleetVehicleListDTO::Wrapper one)
	{
		this->fleetVehicles->push_back(one);
	}
};

/**
 * Fleet add data transfer object
 */
class FleetAddDTO : public oatpp::DTO
{
	DTO_INIT(FleetAddDTO, DTO);
	// Shorthand code
	API_DTO_FIELD_DEFAULT(String, shorthandCode, ZH_WORDS_GETTER("fleet.field.shorthandCode"));
	// Fleet name
	API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("fleet.field.fleetName"));
	// Captain name
	API_DTO_FIELD_DEFAULT(String, captainName, ZH_WORDS_GETTER("fleet.field.captainName"));
	// Captain telephone
	API_DTO_FIELD_DEFAULT(String, captainPhone, ZH_WORDS_GETTER("fleet.field.captainPhone"));
	// Manager id
	API_DTO_FIELD_DEFAULT(UInt64, managerId, ZH_WORDS_GETTER("fleet.field.managerId"));
	// Remark
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("fleet.field.remark"));
	// Captain id card back picture
	API_DTO_FIELD_DEFAULT(String, captainIdCardBackPic, ZH_WORDS_GETTER("fleet.field.captainIdCardBackPic"));
	// Captain id card front picture
	API_DTO_FIELD_DEFAULT(String, captainIdCardFrontPic, ZH_WORDS_GETTER("fleet.field.captainIdCardFrontPic"));
	// Captain id card number
	API_DTO_FIELD_DEFAULT(String, captainIdCard, ZH_WORDS_GETTER("fleet.field.captainIdCard"));
	// Bank type
	API_DTO_FIELD_DEFAULT(String, bankType, ZH_WORDS_GETTER("fleet.field.bankType"));
	// Account name
	API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("fleet.field.accountName"));
	// Bank account
	API_DTO_FIELD_DEFAULT(String, bankAccount, ZH_WORDS_GETTER("fleet.field.bankAccount"));
	// Bank name
	API_DTO_FIELD_DEFAULT(String, bankName, ZH_WORDS_GETTER("fleet.field.bankName"));
	// Bank branch name
	API_DTO_FIELD_DEFAULT(String, bankBranchName, ZH_WORDS_GETTER("fleet.field.bankBranchName"));
	// Default flag
	API_DTO_FIELD_DEFAULT(Int32, defaultFlag, ZH_WORDS_GETTER("fleet.field.defaultFlag"));
	// Attachment (front side of the bank card)
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("fleet.field.attachment"));

	// 关联一个PayloadDTO负载数据对象
	CC_SYNTHESIZE(const PayloadDTO*, _payload, Payload);

public:
	//数据校验
	std::string validate()
	{
		//若没有传值或者传入的值为空字符串，则返回错误提示
		//只校验原型图中新增时必须填入的字段
		if (!shorthandCode || shorthandCode->empty())
			return "shorthand code invalidate.";
		if (!fleetName || fleetName->empty())
			return "fleet name invalidate.";
		if (!defaultFlag)
			return "default flag invalidate.";
		return "";
	}
};

class FleetBankDTO : public oatpp::DTO
{
	DTO_INIT(FleetBankDTO, DTO);
	API_DTO_FIELD_DEFAULT(String, accountName, ZH_WORDS_GETTER("fleet.field.accountName"));
	API_DTO_FIELD_DEFAULT(String, bankAccount, ZH_WORDS_GETTER("fleet.field.bankAccount"));
	API_DTO_FIELD_DEFAULT(String, bankName, ZH_WORDS_GETTER("fleet.field.bankName"));
	API_DTO_FIELD_DEFAULT(String, bankBranchName, ZH_WORDS_GETTER("fleet.field.bankBranchName"));
	API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("fleet.field.attachment"));
	API_DTO_FIELD_DEFAULT(Int32, defaultFlag, ZH_WORDS_GETTER("fleet.field.defaultFlag"));
};

//车队详情数据传输对象（用于查看车队，银行卡显示多张）
class FleetDetailDTO : public oatpp::DTO
{
	DTO_INIT(FleetDetailDTO, DTO);
	// Fleet id
	//API_DTO_FIELD_DEFAULT(Int64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"));
	// Shorthand code
	API_DTO_FIELD_DEFAULT(String, shorthandCode, ZH_WORDS_GETTER("fleet.field.shorthandCode"));
	// Fleet name
	API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("fleet.field.fleetName"));
	// Captain name
	API_DTO_FIELD_DEFAULT(String, captainName, ZH_WORDS_GETTER("fleet.field.captainName"));
	// Captain telephone
	API_DTO_FIELD_DEFAULT(String, captainTelephone, ZH_WORDS_GETTER("fleet.field.captainTelephone"));
	// Manager id
	//API_DTO_FIELD_DEFAULT(Int64, managerId, ZH_WORDS_GETTER("fleet.field.managerId"));
	// Remark
	API_DTO_FIELD_DEFAULT(String, remark, ZH_WORDS_GETTER("fleet.field.remark"));
	// Captain id card back picture
	API_DTO_FIELD_DEFAULT(String, captainIdCardBackPic, ZH_WORDS_GETTER("fleet.field.captainIdCardBackPic"));
	// Captain id card front picture
	API_DTO_FIELD_DEFAULT(String, captainIdCardFrontPic, ZH_WORDS_GETTER("fleet.field.captainIdCardFrontPic"));
	// Captain id card number
	API_DTO_FIELD_DEFAULT(String, captainIdCard, ZH_WORDS_GETTER("fleet.field.captainIdCard"));
	// Create user name
	API_DTO_FIELD_DEFAULT(String, createUserName, ZH_WORDS_GETTER("fleet.field.createUserName"));
	// Create Time
	API_DTO_FIELD_DEFAULT(String, createTime, ZH_WORDS_GETTER("fleet.field.createTime"));
	// Mutiple banks
	API_DTO_FIELD_DEFAULT(List<FleetBankDTO::Wrapper>, banks,ZH_WORDS_GETTER("fleet.field.banks"));
};

/**
 * Fleet data transfer object (used when modifying fleet，bank card is showed as one)
 */
class FleetDTO : public FleetAddDTO
{
	DTO_INIT(FleetDTO, FleetAddDTO);
	// Fleet id
	API_DTO_FIELD_DEFAULT(String, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"));

public:
	//数据校验
	std::string validate()
	{
		// 车队 ID 必须是 uint64_t 范围内的大于 0 的整数
		if (!fleetId || fleetId->empty())
			return "fleetId invalidate.";

		const std::string id = fleetId.getValue("");
		if (id.find_first_not_of("0123456789") != std::string::npos)
			return "fleetId invalidate.";

		try
		{
			if (std::stoull(id) == 0)
				return "fleetId invalidate.";
		}
		catch (const std::exception&)
		{
			return "fleetId invalidate.";
		}
		if (!fleetName || fleetName->empty())
			return "fleet name invalidate.";

		// 是否默认必须传，0 表示否，1 表示是
		if (!defaultFlag || (defaultFlag != 0 && defaultFlag != 1))
			return "default flag invalidate.";
		return "";
	}
};

/**
 * Fleet list data transfer object
 */
class FleetListDTO : public oatpp::DTO
{
	DTO_INIT(FleetListDTO, DTO);
	// Fleet id
	API_DTO_FIELD_DEFAULT(UInt64, fleetId, ZH_WORDS_GETTER("fleet.field.fleetId"));
	// Fleet name
	API_DTO_FIELD_DEFAULT(String, fleetName, ZH_WORDS_GETTER("fleet.field.fleetName"));
	// Captain name
	API_DTO_FIELD_DEFAULT(String, captainName, ZH_WORDS_GETTER("fleet.field.captainName"));
	// Captain telephone
	API_DTO_FIELD_DEFAULT(String, captainTelephone, ZH_WORDS_GETTER("fleet.field.captainTelephone"));
	// Audit status
	API_DTO_FIELD_DEFAULT(Int32, auditStatus, ZH_WORDS_GETTER("fleet.field.auditStatus"));
};

/**
 * Fleet page data transfer object
 */
class FleetPageDTO : public PageDTO<FleetListDTO::Wrapper>
{
	DTO_INIT(FleetPageDTO, PageDTO<FleetListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_FLEET_DTO_
