package com.zeroone.star.employee.entity;

import com.baomidou.mybatisplus.annotation.*;

import java.time.LocalDateTime;
import lombok.Data;

/**
 * OA企业模块

 * @TableName t_oa_enterprise
 */
@TableName(value ="t_oa_enterprise")
@Data
public class Enterprise {
    /**
     * 企业ID
     */
    @TableId(value = "enterprise_id", type = IdType.ASSIGN_ID)
    private Long enterpriseId;

    /**
     * 企业名称
     */
    private String enterpriseName;

    /**
     * 企业logo
     */
    private String enterpriseLogo;

    /**
     * 域名列表，逗号分割
     */
    private String domainName;

    /**
     * 是否平台端账号
     */
    private Integer platformFlag;

    /**
     * 类型
     */
    private Integer type;

    /**
     * 
     */
    private String accessKey;

    /**
     * 统一社会信用代码
     */
    private String unifiedSocialCreditCode;

    /**
     * 道路运输经营许可证
     */
    private String networkFreightTransportCode;

    /**
     * 联系人
     */
    private String contact;

    /**
     * 联系人电话
     */
    private String contactPhone;

    /**
     * 邮箱
     */
    private String email;

    /**
     * 省份
     */
    private String province;

    /**
     * 省份名称
     */
    private String provinceName;

    /**
     * 市
     */
    private String city;

    /**
     * 城市名称
     */
    private String cityName;

    /**
     * 区县
     */
    private String district;

    /**
     * 区县名称
     */
    private String districtName;

    /**
     * 详细地址
     */
    private String address;

    /**
     * 营业执照
     */
    private String businessLicense;

    /**
     * 企业简称
     */
    private String enterpriseShortName;

    /**
     * 站点名称
     */
    private String websiteName;

    /**
     * 站点描述
     */
    private String websiteDesc;

    /**
     * 站点备案号
     */
    private String beiAnNo;

    /**
     * 禁用状态
     */
    private Integer disabledFlag;

    /**
     * 删除状态
     */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;

    @Override
    public boolean equals(Object that) {
        if (this == that) {
            return true;
        }
        if (that == null) {
            return false;
        }
        if (getClass() != that.getClass()) {
            return false;
        }
        Enterprise other = (Enterprise) that;
        return (this.getEnterpriseId() == null ? other.getEnterpriseId() == null : this.getEnterpriseId().equals(other.getEnterpriseId()))
            && (this.getEnterpriseName() == null ? other.getEnterpriseName() == null : this.getEnterpriseName().equals(other.getEnterpriseName()))
            && (this.getEnterpriseLogo() == null ? other.getEnterpriseLogo() == null : this.getEnterpriseLogo().equals(other.getEnterpriseLogo()))
            && (this.getDomainName() == null ? other.getDomainName() == null : this.getDomainName().equals(other.getDomainName()))
            && (this.getPlatformFlag() == null ? other.getPlatformFlag() == null : this.getPlatformFlag().equals(other.getPlatformFlag()))
            && (this.getType() == null ? other.getType() == null : this.getType().equals(other.getType()))
            && (this.getAccessKey() == null ? other.getAccessKey() == null : this.getAccessKey().equals(other.getAccessKey()))
            && (this.getUnifiedSocialCreditCode() == null ? other.getUnifiedSocialCreditCode() == null : this.getUnifiedSocialCreditCode().equals(other.getUnifiedSocialCreditCode()))
            && (this.getNetworkFreightTransportCode() == null ? other.getNetworkFreightTransportCode() == null : this.getNetworkFreightTransportCode().equals(other.getNetworkFreightTransportCode()))
            && (this.getContact() == null ? other.getContact() == null : this.getContact().equals(other.getContact()))
            && (this.getContactPhone() == null ? other.getContactPhone() == null : this.getContactPhone().equals(other.getContactPhone()))
            && (this.getEmail() == null ? other.getEmail() == null : this.getEmail().equals(other.getEmail()))
            && (this.getProvince() == null ? other.getProvince() == null : this.getProvince().equals(other.getProvince()))
            && (this.getProvinceName() == null ? other.getProvinceName() == null : this.getProvinceName().equals(other.getProvinceName()))
            && (this.getCity() == null ? other.getCity() == null : this.getCity().equals(other.getCity()))
            && (this.getCityName() == null ? other.getCityName() == null : this.getCityName().equals(other.getCityName()))
            && (this.getDistrict() == null ? other.getDistrict() == null : this.getDistrict().equals(other.getDistrict()))
            && (this.getDistrictName() == null ? other.getDistrictName() == null : this.getDistrictName().equals(other.getDistrictName()))
            && (this.getAddress() == null ? other.getAddress() == null : this.getAddress().equals(other.getAddress()))
            && (this.getBusinessLicense() == null ? other.getBusinessLicense() == null : this.getBusinessLicense().equals(other.getBusinessLicense()))
            && (this.getEnterpriseShortName() == null ? other.getEnterpriseShortName() == null : this.getEnterpriseShortName().equals(other.getEnterpriseShortName()))
            && (this.getWebsiteName() == null ? other.getWebsiteName() == null : this.getWebsiteName().equals(other.getWebsiteName()))
            && (this.getWebsiteDesc() == null ? other.getWebsiteDesc() == null : this.getWebsiteDesc().equals(other.getWebsiteDesc()))
            && (this.getBeiAnNo() == null ? other.getBeiAnNo() == null : this.getBeiAnNo().equals(other.getBeiAnNo()))
            && (this.getDisabledFlag() == null ? other.getDisabledFlag() == null : this.getDisabledFlag().equals(other.getDisabledFlag()))
            && (this.getDeletedFlag() == null ? other.getDeletedFlag() == null : this.getDeletedFlag().equals(other.getDeletedFlag()))
            && (this.getCreateUserId() == null ? other.getCreateUserId() == null : this.getCreateUserId().equals(other.getCreateUserId()))
            && (this.getCreateUserName() == null ? other.getCreateUserName() == null : this.getCreateUserName().equals(other.getCreateUserName()))
            && (this.getCreateTime() == null ? other.getCreateTime() == null : this.getCreateTime().equals(other.getCreateTime()))
            && (this.getUpdateTime() == null ? other.getUpdateTime() == null : this.getUpdateTime().equals(other.getUpdateTime()));
    }

    @Override
    public int hashCode() {
        final int prime = 31;
        int result = 1;
        result = prime * result + ((getEnterpriseId() == null) ? 0 : getEnterpriseId().hashCode());
        result = prime * result + ((getEnterpriseName() == null) ? 0 : getEnterpriseName().hashCode());
        result = prime * result + ((getEnterpriseLogo() == null) ? 0 : getEnterpriseLogo().hashCode());
        result = prime * result + ((getDomainName() == null) ? 0 : getDomainName().hashCode());
        result = prime * result + ((getPlatformFlag() == null) ? 0 : getPlatformFlag().hashCode());
        result = prime * result + ((getType() == null) ? 0 : getType().hashCode());
        result = prime * result + ((getAccessKey() == null) ? 0 : getAccessKey().hashCode());
        result = prime * result + ((getUnifiedSocialCreditCode() == null) ? 0 : getUnifiedSocialCreditCode().hashCode());
        result = prime * result + ((getNetworkFreightTransportCode() == null) ? 0 : getNetworkFreightTransportCode().hashCode());
        result = prime * result + ((getContact() == null) ? 0 : getContact().hashCode());
        result = prime * result + ((getContactPhone() == null) ? 0 : getContactPhone().hashCode());
        result = prime * result + ((getEmail() == null) ? 0 : getEmail().hashCode());
        result = prime * result + ((getProvince() == null) ? 0 : getProvince().hashCode());
        result = prime * result + ((getProvinceName() == null) ? 0 : getProvinceName().hashCode());
        result = prime * result + ((getCity() == null) ? 0 : getCity().hashCode());
        result = prime * result + ((getCityName() == null) ? 0 : getCityName().hashCode());
        result = prime * result + ((getDistrict() == null) ? 0 : getDistrict().hashCode());
        result = prime * result + ((getDistrictName() == null) ? 0 : getDistrictName().hashCode());
        result = prime * result + ((getAddress() == null) ? 0 : getAddress().hashCode());
        result = prime * result + ((getBusinessLicense() == null) ? 0 : getBusinessLicense().hashCode());
        result = prime * result + ((getEnterpriseShortName() == null) ? 0 : getEnterpriseShortName().hashCode());
        result = prime * result + ((getWebsiteName() == null) ? 0 : getWebsiteName().hashCode());
        result = prime * result + ((getWebsiteDesc() == null) ? 0 : getWebsiteDesc().hashCode());
        result = prime * result + ((getBeiAnNo() == null) ? 0 : getBeiAnNo().hashCode());
        result = prime * result + ((getDisabledFlag() == null) ? 0 : getDisabledFlag().hashCode());
        result = prime * result + ((getDeletedFlag() == null) ? 0 : getDeletedFlag().hashCode());
        result = prime * result + ((getCreateUserId() == null) ? 0 : getCreateUserId().hashCode());
        result = prime * result + ((getCreateUserName() == null) ? 0 : getCreateUserName().hashCode());
        result = prime * result + ((getCreateTime() == null) ? 0 : getCreateTime().hashCode());
        result = prime * result + ((getUpdateTime() == null) ? 0 : getUpdateTime().hashCode());
        return result;
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append(getClass().getSimpleName());
        sb.append(" [");
        sb.append("Hash = ").append(hashCode());
        sb.append(", enterpriseId=").append(enterpriseId);
        sb.append(", enterpriseName=").append(enterpriseName);
        sb.append(", enterpriseLogo=").append(enterpriseLogo);
        sb.append(", domainName=").append(domainName);
        sb.append(", platformFlag=").append(platformFlag);
        sb.append(", type=").append(type);
        sb.append(", accessKey=").append(accessKey);
        sb.append(", unifiedSocialCreditCode=").append(unifiedSocialCreditCode);
        sb.append(", networkFreightTransportCode=").append(networkFreightTransportCode);
        sb.append(", contact=").append(contact);
        sb.append(", contactPhone=").append(contactPhone);
        sb.append(", email=").append(email);
        sb.append(", province=").append(province);
        sb.append(", provinceName=").append(provinceName);
        sb.append(", city=").append(city);
        sb.append(", cityName=").append(cityName);
        sb.append(", district=").append(district);
        sb.append(", districtName=").append(districtName);
        sb.append(", address=").append(address);
        sb.append(", businessLicense=").append(businessLicense);
        sb.append(", enterpriseShortName=").append(enterpriseShortName);
        sb.append(", websiteName=").append(websiteName);
        sb.append(", websiteDesc=").append(websiteDesc);
        sb.append(", beiAnNo=").append(beiAnNo);
        sb.append(", disabledFlag=").append(disabledFlag);
        sb.append(", deletedFlag=").append(deletedFlag);
        sb.append(", createUserId=").append(createUserId);
        sb.append(", createUserName=").append(createUserName);
        sb.append(", createTime=").append(createTime);
        sb.append(", updateTime=").append(updateTime);
        sb.append("]");
        return sb.toString();
    }
}