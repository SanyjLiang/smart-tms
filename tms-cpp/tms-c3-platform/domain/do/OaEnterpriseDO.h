#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: lixiangwan
 @Date: 2026/11/23 19:30:00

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
#ifndef _OA_ENTERPRISE_DO_
#define _OA_ENTERPRISE_DO_

#include "DoInclude.h"

/**
 * OA enterprise data object, maps table t_oa_enterprise.
 * This file is a copy of the public module version, the table is shared
 * by both the public module and the platform module.
 */
class OaEnterpriseDO : public BaseDO
{
	// Primary key, bigint
	MYSQL_SYNTHESIZE(uint64_t, enterpriseId, EnterpriseId);
	// Enterprise name, varchar(255)
	MYSQL_SYNTHESIZE(string, enterpriseName, EnterpriseName);
	// Enterprise logo, varchar(255), nullable
	MYSQL_SYNTHESIZE(string, enterpriseLogo, EnterpriseLogo);
	// Domain name list, separated by comma, nullable
	MYSQL_SYNTHESIZE(string, domainName, DomainName);
	// Platform account flag, tinyint
	MYSQL_SYNTHESIZE(int, platformFlag, PlatformFlag);
	// Enterprise type, int
	MYSQL_SYNTHESIZE(int, type, Type);
	// Access key, varchar(100), nullable
	MYSQL_SYNTHESIZE(string, accessKey, AccessKey);
	// Unified social credit code, varchar(255)
	MYSQL_SYNTHESIZE(string, unifiedSocialCreditCode, UnifiedSocialCreditCode);
	// Road transport business license, varchar(255), nullable
	MYSQL_SYNTHESIZE(string, networkFreightTransportCode, NetworkFreightTransportCode);
	// Contact person, varchar(100)
	MYSQL_SYNTHESIZE(string, contact, Contact);
	// Contact phone, varchar(100)
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	// Email, varchar(100), nullable
	MYSQL_SYNTHESIZE(string, email, Email);
	// Province code, nullable
	MYSQL_SYNTHESIZE(string, province, Province);
	// Province name, nullable
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// City code, nullable
	MYSQL_SYNTHESIZE(string, city, City);
	// City name, nullable
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// District code, nullable
	MYSQL_SYNTHESIZE(string, district, District);
	// District name, nullable
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// Detail address, nullable
	MYSQL_SYNTHESIZE(string, address, Address);
	// Business license, nullable
	MYSQL_SYNTHESIZE(string, businessLicense, BusinessLicense);
	// Enterprise short name, nullable
	MYSQL_SYNTHESIZE(string, enterpriseShortName, EnterpriseShortName);
	// Website name, nullable
	MYSQL_SYNTHESIZE(string, websiteName, WebsiteName);
	// Website description, text, nullable
	MYSQL_SYNTHESIZE(string, websiteDesc, WebsiteDesc);
	// Website record number, nullable
	MYSQL_SYNTHESIZE(string, beiAnNo, BeiAnNo);
	// Disabled flag, tinyint
	MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
	// Deleted flag, tinyint
	MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
	// Creator id, bigint
	MYSQL_SYNTHESIZE(uint64_t, createUserId, CreateUserId);
	// Creator name, varchar(50)
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create time, datetime
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time, datetime
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	OaEnterpriseDO() : BaseDO("t_oa_enterprise")
	{
		MYSQL_ADD_FIELD_PK("enterprise_id", "ull", enterpriseId);
		MYSQL_ADD_FIELD("enterprise_name", "s", enterpriseName);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_logo", "s", enterpriseLogo, true);
		MYSQL_ADD_FIELD_NULLABLE("domain_name", "s", domainName, true);
		MYSQL_ADD_FIELD("platform_flag", "i", platformFlag);
		MYSQL_ADD_FIELD("type", "i", type);
		MYSQL_ADD_FIELD_NULLABLE("access_key", "s", accessKey, true);
		MYSQL_ADD_FIELD("unified_social_credit_code", "s", unifiedSocialCreditCode);
		MYSQL_ADD_FIELD_NULLABLE("network_freight_transport_code", "s", networkFreightTransportCode, true);
		MYSQL_ADD_FIELD("contact", "s", contact);
		MYSQL_ADD_FIELD("contact_phone", "s", contactPhone);
		MYSQL_ADD_FIELD_NULLABLE("email", "s", email, true);
		MYSQL_ADD_FIELD_NULLABLE("province", "s", province, true);
		MYSQL_ADD_FIELD_NULLABLE("province_name", "s", provinceName, true);
		MYSQL_ADD_FIELD_NULLABLE("city", "s", city, true);
		MYSQL_ADD_FIELD_NULLABLE("city_name", "s", cityName, true);
		MYSQL_ADD_FIELD_NULLABLE("district", "s", district, true);
		MYSQL_ADD_FIELD_NULLABLE("district_name", "s", districtName, true);
		MYSQL_ADD_FIELD_NULLABLE("address", "s", address, true);
		MYSQL_ADD_FIELD_NULLABLE("business_license", "s", businessLicense, true);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_short_name", "s", enterpriseShortName, true);
		MYSQL_ADD_FIELD_NULLABLE("website_name", "s", websiteName, true);
		MYSQL_ADD_FIELD_NULLABLE("website_desc", "s", websiteDesc, true);
		MYSQL_ADD_FIELD_NULLABLE("bei_an_no", "s", beiAnNo, true);
		MYSQL_ADD_FIELD("disabled_flag", "i", disabledFlag);
		MYSQL_ADD_FIELD("deleted_flag", "i", deletedFlag);
		MYSQL_ADD_FIELD("create_user_id", "ull", createUserId);
		MYSQL_ADD_FIELD("create_user_name", "s", createUserName);
		MYSQL_ADD_FIELD("create_time", "dt", createTime);
		MYSQL_ADD_FIELD("update_time", "dt", updateTime);
	}
};

typedef std::shared_ptr<OaEnterpriseDO> PtrOaEnterpriseDO;

#endif // !_OA_ENTERPRISE_DO_
