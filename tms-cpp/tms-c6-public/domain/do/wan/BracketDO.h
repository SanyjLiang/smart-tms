#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/10/25 11:52:32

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
#ifndef _BRACKET_DO_
#define _BRACKET_DO_
#include "../DoInclude.h"

/**
 * 托架表(t_bracket)数据对象
 */
class BracketDO : public BaseDO
{
	// 托架ID（主键）
	MYSQL_SYNTHESIZE(int64_t, bracketId, BracketId);
	// 企业id
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// 经营方式
	MYSQL_SYNTHESIZE(int, businessMode, BusinessMode);
	// 托架号
	MYSQL_SYNTHESIZE(string, bracketNo, BracketNo);
	// 负责人
	MYSQL_SYNTHESIZE(int64_t, managerId, ManagerId);
	// 速记码
	MYSQL_SYNTHESIZE(string, shorthandCode, ShorthandCode);
	// 重量
	MYSQL_SYNTHESIZE(double, weight, Weight);
	// 载重
	MYSQL_SYNTHESIZE(double, tonnage, Tonnage);
	// 型号
	MYSQL_SYNTHESIZE(string, type, Type);
	// 使用性质
	MYSQL_SYNTHESIZE(string, nature, Nature);
	// 行驶证照片
	MYSQL_SYNTHESIZE(string, drivingLicensePic, DrivingLicensePic);
	// 行驶证附件
	MYSQL_SYNTHESIZE(string, drivingLicenseAttachment, DrivingLicenseAttachment);
	// 发证机关
	MYSQL_SYNTHESIZE(string, issuingOrganizations, IssuingOrganizations);
	// 注册日期
	MYSQL_SYNTHESIZE(string, registerTime, RegisterTime);
	// 发证日期
	MYSQL_SYNTHESIZE(string, issueTime, IssueTime);
	// 到期日期
	MYSQL_SYNTHESIZE(string, expireTime, ExpireTime);
	// 行驶证副本照片
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypePic, DrivingLicenseEctypePic);
	// 行驶证副本附件
	MYSQL_SYNTHESIZE(string, drivingLicenseEctypeAttachment, DrivingLicenseEctypeAttachment);
	// 审核状态：1待审核 2审核通过 3驳回
	MYSQL_SYNTHESIZE(int, auditStatus, AuditStatus);
	// 审核备注
	MYSQL_SYNTHESIZE(string, auditRemark, AuditRemark);
	// 所属人
	MYSQL_SYNTHESIZE(string, owner, Owner);
	// 所属人性质
	MYSQL_SYNTHESIZE(int, ownerType, OwnerType);
	// 住址
	MYSQL_SYNTHESIZE(string, address, Address);
	// 车辆识别代码
	MYSQL_SYNTHESIZE(string, vin, Vin);
	// 车牌颜色代码
	MYSQL_SYNTHESIZE(int, plateColorCode, PlateColorCode);
	// 备注
	MYSQL_SYNTHESIZE(string, remark, Remark);
	// 删除状态：0正常 1已删除
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// 创建人ID
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// 创建人名称
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// 创建人类型
	MYSQL_SYNTHESIZE(int, createUserType, CreateUserType);
	// 创建人类型描述
	MYSQL_SYNTHESIZE(string, createUserTypeDesc, CreateUserTypeDesc);
	// 更新人ID
	MYSQL_SYNTHESIZE(int64_t, updateUserId, UpdateUserId);
	// 更新人名称
	MYSQL_SYNTHESIZE(string, updateUserName, UpdateUserName);
	// 更新时间
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
	// 创建时间
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
public:
	BracketDO() : BaseDO("t_bracket")
	{
		MYSQL_ADD_FIELD_PK("bracket_id", "ll", bracketId);
		MYSQL_ADD_FIELD("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD("business_mode", "i", businessMode);
		MYSQL_ADD_FIELD("bracket_no", "s", bracketNo);
		MYSQL_ADD_FIELD("manager_id", "ll", managerId);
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
		MYSQL_ADD_FIELD("audit_status", "i", auditStatus);
		MYSQL_ADD_FIELD("audit_remark", "s", auditRemark);
		MYSQL_ADD_FIELD("owner", "s", owner);
		MYSQL_ADD_FIELD("owner_type", "i", ownerType);
		MYSQL_ADD_FIELD("address", "s", address);
		MYSQL_ADD_FIELD("vin", "s", vin);
		MYSQL_ADD_FIELD("plate_color_code", "i", plateColorCode);
		MYSQL_ADD_FIELD("remark", "s", remark);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ll", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_user_type", "i", createUserType);
		MYSQL_ADD_FIELD("create_user_type_desc", "s", createUserTypeDesc);
		MYSQL_ADD_FIELD("update_user_id", "ll", updateUserId);
		MYSQL_ADD_FIELD("update_user_name", "s", updateUserName);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
	}
};

// 给BracketDO智能指针设定一个别名方便使用
typedef std::shared_ptr<BracketDO> PtrBracketDO;
#endif // !_BRACKET_DO_

