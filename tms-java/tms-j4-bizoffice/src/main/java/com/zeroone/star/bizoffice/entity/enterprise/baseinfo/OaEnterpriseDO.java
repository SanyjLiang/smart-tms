package com.zeroone.star.bizoffice.entity.enterprise.baseinfo;


import com.baomidou.mybatisplus.annotation.*;
import lombok.Getter;
import lombok.Setter;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA企业详情
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author BMXB
 * @version 1.0.0
 */

@Getter
@Setter
@TableName("t_oa_enterprise")
public class OaEnterpriseDO {
    /**
     * 企业ID
     */
    @TableId(value = "enterprise_id", type = IdType.ASSIGN_ID)
    private Long enterpriseId;

    /**
     * 企业名称
     */
    @TableField("enterprise_name")
    private String enterpriseName;

    /**
     * 企业logo
     */
    @TableField("enterprise_logo")
    private String enterpriseLogo;

    /**
     * 域名
     */
    @TableField("domain_name")
    private String domainName;

    /**
     * 平台标识
     */
    @TableField("platform_flag")
    private Boolean  platformFlag;

    /**
     * 类型
     */
    @TableField("type")
    private Integer type;

    /**
     * 访问密钥
     */
    @TableField("access_key")
    private String accessKey;

    /**
     * 统一社会信用代码
     */
    @TableField("unified_social_credit_code")
    private String unifiedSocialCreditCode;

    /**
     * 网络货运运输证编号
     */
    @TableField("network_freight_transport_code")
    private String networkFreightTransportCode;

    /**
     * 联系人
     */
    @TableField("contact")
    private String contact;

    /**
     * 联系人电话
     */
    @TableField("contact_phone")
    private String contactPhone;

    /**
     * 邮箱
     */
    @TableField("email")
    private String email;

    /**
     * 省份
     */
    @TableField("province")
    private Integer province;

    /**
     * 省份名称
     */
    @TableField("province_name")
    private String provinceName;

    /**
     * 市
     */
    @TableField("city")
    private Integer city;

    /**
     * 市名称
     */
    @TableField("city_name")
    private String cityName;

    /**
     * 区
     */
    @TableField("district")
    private Integer district;

    /**
     * 区名称
     */
    @TableField("district_name")
    private String districtName;

    /**
     * 详细地址
     */
    @TableField("address")
    private String address;

    /**
     * 营业执照
     */
    @TableField("business_license")
    private String businessLicense;

    /**
     * 企业简称
     */
    @TableField("enterprise_short_name")
    private String enterpriseShortName;

    /**
     * 网站名称
     */
    @TableField("website_name")
    private String websiteName;

    /**
     * 网站描述
     */
    @TableField("website_desc")
    private String websiteDesc;

    /**
     * 豫ICP备编号
     */
    @TableField("bei_an_no")
    private String beiAnNo;

    /**
     * 禁用标志
     */
    @TableField("disabled_flag")
    private Boolean  disabledFlag;

    /**
     * 删除标志
     */
    @TableLogic
    @TableField("deleted_flag")
    private Boolean  deletedFlag;

    /**
     * 创建用户ID
     */
    @TableField("create_user_id")
    private Long createUserId;

    /**
     * 创建用户名称
     */
    @TableField("create_user_name")
    private String createUserName;

    /**
     * 创建时间
     */
    @TableField("create_time")
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField("update_time")
    private LocalDateTime  updateTime;

}
