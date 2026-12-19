#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: tanqian
 @Date: 2026/11/23 20:30:00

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
#ifndef _BRACKETDO_H__
#define _BRACKETDO_H__

#include "DoInclude.h"

#include <cstdint>
// t_bracket 表实体
class BracketDO : public BaseDO
{
	// 托架ID
	MYSQL_SYNTHESIZE(uint64_t, bracketId, BracketId);
	// 企业id
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// 经营方式
	MYSQL_SYNTHESIZE(int32_t, businessMode, BusinessMode);
	// 托架号
	MYSQL_SYNTHESIZE(std::string, bracketNo, BracketNo);
	// 负责人
	MYSQL_SYNTHESIZE(uint64_t, managerId, ManagerId);
	// 速记码
	MYSQL_SYNTHESIZE(std::string, shorthandCode, ShorthandCode);
	// 重量
	MYSQL_SYNTHESIZE(double, weight, Weight);
	// 载重
	MYSQL_SYNTHESIZE(double, tonnage, Tonnage);
	// 型号
	MYSQL_SYNTHESIZE(std::string, type, Type);
	// 使用性质
	MYSQL_SYNTHESIZE(std::string, nature, Nature);
	// 行驶证照片
	MYSQL_SYNTHESIZE(std::string, drivingLicensePic, DrivingLicensePic);
	// 行驶证附件
	MYSQL_SYNTHESIZE(std::string, drivingLicenseAttachment, DrivingLicenseAttachment);
	// 发证机关
	MYSQL_SYNTHESIZE(std::string, issuingOrganizations, IssuingOrganizations);
	// 注册日期
	MYSQL_SYNTHESIZE(std::string, registerTime, RegisterTime);
	// 发证日期
	MYSQL_SYNTHESIZE(std::string, issueTime, IssueTime);
	// 到期日期
	MYSQL_SYNTHESIZE(std::string, expireTime, ExpireTime);
	// 行驶证副本
	MYSQL_SYNTHESIZE(std::string, drivingLicenseEctypePic, DrivingLicenseEctypePic);
	// 行驶证副本附件
	MYSQL_SYNTHESIZE(std::string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	// 审核状态：1 待审 / 2 通过 / 3 驳回
	MYSQL_SYNTHESIZE(int32_t, auditStatus, AuditStatus);
	// 审核备注
	MYSQL_SYNTHESIZE(std::string, auditRemark, AuditRemark);
	// 所属人
	MYSQL_SYNTHESIZE(std::string, owner, Owner);
	// 所属人性质
	MYSQL_SYNTHESIZE(int32_t, ownerType, OwnerType);
	// 住址
	MYSQL_SYNTHESIZE(std::string, address, Address);
	// 车辆识别代码
	MYSQL_SYNTHESIZE(std::string, vin, Vin);
	// 车牌颜色代码
	MYSQL_SYNTHESIZE(int32_t, plateColorCode, PlateColorCode);
	// 备注
	MYSQL_SYNTHESIZE(std::string, remark, Remark);
	// 删除标记：0 正常 / 1 已删除
	MYSQL_SYNTHESIZE(int32_t, deletedFlag, DeletedFlag);
	// 创建人ID
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// 创建人姓名
	MYSQL_SYNTHESIZE(std::string, createUserName, CreateUserName);
	// 创建人类型
	MYSQL_SYNTHESIZE(int32_t, createUserType, CreateUserType);
	// 创建人类型描述
	MYSQL_SYNTHESIZE(std::string, createUserTypeDesc, CreateUserTypeDesc);
	// 修改人ID
	MYSQL_SYNTHESIZE(uint64_t, updateUserId, UpdateUserId);
	// 修改人姓名
	MYSQL_SYNTHESIZE(std::string, updateUserName, UpdateUserName);
	// 更新时间
	MYSQL_SYNTHESIZE(std::string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(std::string, createTime, CreateTime);
public:
	BracketDO() : BaseDO("t_bracket")
	{
		MYSQL_ADD_FIELD_PK("bracket_id", "ull", bracketId);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_id", "ull", enterpriseId, false);
		MYSQL_ADD_FIELD_NULLABLE("business_mode", "i", businessMode, false);
		MYSQL_ADD_FIELD_NULLABLE("bracket_no", "s", bracketNo, false);
		MYSQL_ADD_FIELD("manager_id", "ull", managerId);
		MYSQL_ADD_FIELD("shorthand_code", "s", shorthandCode);
		MYSQL_ADD_FIELD("weight", "d", weight);
		MYSQL_ADD_FIELD("tonnage", "d", tonnage);
		MYSQL_ADD_FIELD("type", "s", type);
		MYSQL_ADD_FIELD("nature", "s", nature);
		MYSQL_ADD_FIELD("driving_license_pic", "s", drivingLicensePic);
		MYSQL_ADD_FIELD("driving_license_attachment", "s", drivingLicenseAttachment);
		MYSQL_ADD_FIELD("issuing_organizations", "s", issuingOrganizations);
		MYSQL_ADD_FIELD("register_time", "dt", registerTime);
		MYSQL_ADD_FIELD("issue_time", "dt", issueTime);
		MYSQL_ADD_FIELD("expire_time", "dt", expireTime);
		MYSQL_ADD_FIELD("driving_license_ectype_pic", "s", drivingLicenseEctypePic);
		MYSQL_ADD_FIELD("driving_license_ectype_attachment", "s", drivingLicenseEctypeAttachment);
		MYSQL_ADD_FIELD_NULLABLE("audit_status", "i", auditStatus, false);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("owner", "s", owner);
		MYSQL_ADD_FIELD("owner_type", "i", ownerType);
		MYSQL_ADD_FIELD("address", "s", address);
		MYSQL_ADD_FIELD("vin", "s", vin);
		MYSQL_ADD_FIELD("plate_color_code", "i", plateColorCode);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ull", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type", "i", createUserType, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_type_desc", "s", createUserTypeDesc, false);
		MYSQL_ADD_FIELD("update_user_id", "ull", updateUserId);
		MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
	}
};

typedef std::shared_ptr<BracketDO> PtrBracketDO;

#endif // !_BRACKETDO_H__
