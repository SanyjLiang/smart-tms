#ifndef _ENTERPRISE_DO_
#define _ENTERPRISE_DO_
#include "../DoInclude.h"

/**
 * 企业信息 数据对象（t_oa_enterprise）
 */
class EnterpriseDO : public BaseDO
{
    // 企业ID
    MYSQL_SYNTHESIZE(int64_t, enterpriseId, EnterpriseId);
    // 企业名称
    MYSQL_SYNTHESIZE(string, enterpriseName, EnterpriseName);
    // 企业logo（可空）
    MYSQL_SYNTHESIZE(string, enterpriseLogo, EnterpriseLogo);
    // 域名列表，逗号分割（可空）
    MYSQL_SYNTHESIZE(string, domainName, DomainName);
    // 是否平台端账号
    MYSQL_SYNTHESIZE(int, platformFlag, PlatformFlag);
    // 类型
    MYSQL_SYNTHESIZE(int, type, Type);
    // 访问密钥（可空）
    MYSQL_SYNTHESIZE(string, accessKey, AccessKey);
    // 统一社会信用代码
    MYSQL_SYNTHESIZE(string, unifiedSocialCreditCode, UnifiedSocialCreditCode);
    // 道路运输经营许可证（可空）
    MYSQL_SYNTHESIZE(string, networkFreightTransportCode, NetworkFreightTransportCode);
    // 联系人
    MYSQL_SYNTHESIZE(string, contact, Contact);
    // 联系人电话
    MYSQL_SYNTHESIZE(string, contactPhone, ContactPhone);
    // 邮箱（可空）
    MYSQL_SYNTHESIZE(string, email, Email);
    // 省份编码（可空）
    MYSQL_SYNTHESIZE(string, province, Province);
    // 省份名称（可空）
    MYSQL_SYNTHESIZE(string, provinceName, ProvinceName);
    // 市编码（可空）
    MYSQL_SYNTHESIZE(string, city, City);
    // 城市名称（可空）
    MYSQL_SYNTHESIZE(string, cityName, CityName);
    // 区县编码（可空）
    MYSQL_SYNTHESIZE(string, district, District);
    // 区县名称（可空）
    MYSQL_SYNTHESIZE(string, districtName, DistrictName);
    // 详细地址（可空）
    MYSQL_SYNTHESIZE(string, address, Address);
    // 营业执照（可空）
    MYSQL_SYNTHESIZE(string, businessLicense, BusinessLicense);
    // 企业简称（可空）
    MYSQL_SYNTHESIZE(string, enterpriseShortName, EnterpriseShortName);
    // 站点名称（可空）
    MYSQL_SYNTHESIZE(string, websiteName, WebsiteName);
    // 站点描述（可空）
    MYSQL_SYNTHESIZE(string, websiteDesc, WebsiteDesc);
    // 站点备案号（可空）
    MYSQL_SYNTHESIZE(string, beiAnNo, BeiAnNo);
    // 禁用状态
    MYSQL_SYNTHESIZE(int, disabledFlag, DisabledFlag);
    // 删除状态
    MYSQL_SYNTHESIZE(int, deletedFlag, DeletedFlag);
    // 创建人ID
    MYSQL_SYNTHESIZE(int64_t, createUserId, CreateUserId);
    // 创建人
    MYSQL_SYNTHESIZE(string, createUserName, CreateUserName);
    // 创建时间
    MYSQL_SYNTHESIZE(string, createTime, CreateTime);
    // 更新时间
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
        MYSQL_ADD_FIELD_NULLABLE("disabled_flag", "i", disabledFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("deleted_flag", "i", deletedFlag, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_id", "ll", createUserId, false);
        MYSQL_ADD_FIELD_NULLABLE("create_user_name", "s", createUserName, false);
        MYSQL_ADD_FIELD_NULLABLE("create_time", "dt", createTime, false);
        MYSQL_ADD_FIELD_NULLABLE("update_time", "dt", updateTime, false);
    }
};

typedef std::shared_ptr<EnterpriseDO> PtrEnterpriseDO;
#endif