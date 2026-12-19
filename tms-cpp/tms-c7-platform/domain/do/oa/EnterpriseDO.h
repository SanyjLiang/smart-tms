#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2026/11/25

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
#ifndef _ENTERPRISE_DO_H_
#define _ENTERPRISE_DO_H_

#include "../DoInclude.h"
#include <cstdint>

/**
 * Database entity for table t_oa_enterprise.
 * Stores the enterprise (tenant) information of the OA system.
 */
class EnterpriseDO : public BaseDO
{
	// Primary key, enterprise id.
	MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
	// Enterprise name.
	MYSQL_SYNTHESIZE(string, enterpriseName, EnterpriseName);
	// Enterprise logo.
	MYSQL_SYNTHESIZE(string, enterpriseLogo, EnterpriseLogo);
	// Domain name list, comma separated.
	MYSQL_SYNTHESIZE(string, domainName, DomainName);
	// Whether it is a platform account.
	MYSQL_SYNTHESIZE(int32_t, platformFlag, PlatformFlag);
	// Type: 1 non-network-freight platform enterprise, 2 network-freight platform enterprise.
	MYSQL_SYNTHESIZE(int32_t, type, Type);
	// Access key.
	MYSQL_SYNTHESIZE(string, accessKey, AccessKey);
	// Unified social credit code.
	MYSQL_SYNTHESIZE(string, unifiedSocialCreditCode, UnifiedSocialCreditCode);
	// Road transport business license.
	MYSQL_SYNTHESIZE(string, networkFreightTransportCode, NetworkFreightTransportCode);
	// Contact person.
	MYSQL_SYNTHESIZE(string, contact, Contact);
	// Contact phone.
	MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
	// Email.
	MYSQL_SYNTHESIZE(string, email, Email);
	// Province code.
	MYSQL_SYNTHESIZE(string, province, Province);
	// Province name.
	MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
	// City code.
	MYSQL_SYNTHESIZE(string, city, City);
	// City name.
	MYSQL_SYNTHESIZE(string, cityName, CityName);
	// District code.
	MYSQL_SYNTHESIZE(string, district, District);
	// District name.
	MYSQL_SYNTHESIZE(string, districtName, DistrictName);
	// Detail address.
	MYSQL_SYNTHESIZE(string, address, Address);
	// Business license.
	MYSQL_SYNTHESIZE(string, businessLicense, BusinessLicense);
	// Enterprise short name.
	MYSQL_SYNTHESIZE(string, enterpriseShortName, EnterpriseShortName);
	// Website name.
	MYSQL_SYNTHESIZE(string, websiteName, WebsiteName);
	// Website description.
	MYSQL_SYNTHESIZE(string, websiteDesc, WebsiteDesc);
	// Website record number.
	MYSQL_SYNTHESIZE(string, beiAnNo, BeiAnNo);
	// Disabled status.
	MYSQL_SYNTHESIZE(bool, disabledFlag, DisabledFlag);
	// Deleted status.
	MYSQL_SYNTHESIZE(bool, deletedFlag, DeletedFlag);
	// Creator id.
	MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
	// Creator name.
	MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
	// Create time.
	MYSQL_SYNTHESIZE(string, createTime, CreateTime);
	// Update time.
	MYSQL_SYNTHESIZE(string, updateTime, UpdateTime);
public:
	EnterpriseDO() : BaseDO("t_oa_enterprise")
	{
		MYSQL_ADD_FIELD_PK("enterprise_id", "ll", enterpriseId);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_name", "s", enterpriseName, false);
		MYSQL_ADD_FIELD_NULLABLE("enterprise_logo", "s", enterpriseLogo, true);
		MYSQL_ADD_FIELD_NULLABLE("domain_name", "s", domainName, true);
		MYSQL_ADD_FIELD_NULLABLE("platform_flag", "i", platformFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("type", "i", type, false);
		MYSQL_ADD_FIELD_NULLABLE("access_key", "s", accessKey, true);
		MYSQL_ADD_FIELD_NULLABLE("unified_social_credit_code", "s", unifiedSocialCreditCode, false);
		MYSQL_ADD_FIELD_NULLABLE("network_freight_transport_code", "s", networkFreightTransportCode, true);
		MYSQL_ADD_FIELD_NULLABLE("contact", "s", contact, false);
		MYSQL_ADD_FIELD_NULLABLE("contact_phone", "s", contactPhone, false);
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
		MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "b", disabledFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "b", deletedFlag, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
		MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
		MYSQL_ADD_FIELD_NULLABLE("create_time", "s", createTime, false);
		MYSQL_ADD_FIELD_NULLABLE("update_time", "s", updateTime, false);
	}
};

// Smart pointer alias for EnterpriseDO.
typedef std::shared_ptr<EnterpriseDO> PtrEnterpriseDO;

#endif // !_ENTERPRISE_DO_H_
