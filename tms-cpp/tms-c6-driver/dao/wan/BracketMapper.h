#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/29 21:10:00
*/
#ifndef _BRACKET_MAPPER_
#define _BRACKET_MAPPER_
#include "Mapper.h"
#include "domain/do/wan/BracketDO.h"

/**
 * 把结果集当前行填充到 DO
 * 说明：按列名取值（不用列序号），35 个字段用序号极易错位；可空列读到 NULL 时
 *      回落为 0 或空串，保证 DO 成员指针非空，避免 DO 转 DTO 时解引用崩溃。
 */
inline void fillBracketDO(BracketDO& data, ResultSet* resultSet)
{
	// 主键与所属企业
	data.setBracketId(resultSet->getInt64("bracket_id"));
	data.setEnterpriseId(resultSet->getInt64("enterprise_id"));
	// 基本信息
	data.setBusinessMode(resultSet->getInt("business_mode"));
	data.setBracketNo(resultSet->getString("bracket_no"));
	data.setManagerId(resultSet->getInt64("manager_id"));
	data.setShorthandCode(resultSet->getString("shorthand_code"));
	// weight/tonnage: nullable decimal(9,2), BracketDO stores them as string
	data.setWeight(resultSet->isNull("weight") ? "" : resultSet->getString("weight").c_str());
	data.setTonnage(resultSet->isNull("tonnage") ? "" : resultSet->getString("tonnage").c_str());
	data.setType(resultSet->getString("type"));
	data.setNature(resultSet->getString("nature"));
	// 行驶证信息
	data.setDrivingLicensePic(resultSet->getString("driving_license_pic"));
	data.setDrivingLicenseAttachment(resultSet->getString("driving_license_attachment"));
	data.setIssuingOrganizations(resultSet->getString("issuing_organizations"));
	data.setRegisterTime(resultSet->getString("register_time"));
	data.setIssueTime(resultSet->getString("issue_time"));
	data.setExpireTime(resultSet->getString("expire_time"));
	data.setDrivingLicenseEctypePic(resultSet->getString("driving_license_ectype_pic"));
	data.setDrivingLicenseEctypeAttachment(resultSet->getString("driving_license_ectype_attachment"));
	// 业务属性
	data.setAuditStatus(resultSet->getInt("audit_status"));
	data.setAuditRemark(resultSet->getString("audit_remark"));
	data.setOwner(resultSet->getString("owner"));
	data.setOwnerType(resultSet->getInt("owner_type"));
	data.setAddress(resultSet->getString("address"));
	data.setVin(resultSet->getString("vin"));
	data.setPlateColorCode(resultSet->getInt("plate_color_code"));
	data.setRemark(resultSet->getString("remark"));
	data.setDeletedFlag(resultSet->getInt("deleted_flag"));
	// 审计字段
	data.setCreateUserId(resultSet->getInt64("create_user_id"));
	data.setCreateUserName(resultSet->getString("create_user_name"));
	data.setCreateUserType(resultSet->getInt("create_user_type"));
	data.setCreateUserTypeDesc(resultSet->getString("create_user_type_desc"));
	data.setUpdateUserId(resultSet->getInt64("update_user_id"));
	data.setUpdateUserName(resultSet->getString("update_user_name"));
	data.setUpdateTime(resultSet->getString("update_time"));
	data.setCreateTime(resultSet->getString("create_time"));
}

/**
 * 托架字段匹配映射-返回实体对象
 */
class BracketMapper : public Mapper<BracketDO>
{
public:
	BracketDO mapper(ResultSet* resultSet) const override
	{
		BracketDO data;
		fillBracketDO(data, resultSet);
		return data;
	}
};

/**
 * 托架字段匹配映射-返回对象指针
 */
class PtrBracketMapper : public Mapper<PtrBracketDO>
{
public:
	PtrBracketDO mapper(ResultSet* resultSet) const override
	{
		auto data = std::make_shared<BracketDO>();
		fillBracketDO(*data, resultSet);
		return data;
	}
};
#endif // !_BRACKET_MAPPER_
