package com.zeroone.star.sysmanager.entity;

import com.baomidou.mybatisplus.annotation.*;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 企业数据对象
 *   对应表t_oa_enterprise
 * </p>
 *
 * @author kejianshan
 * @since 2026-11-23
 */

@Data
@TableName("t_oa_enterprise")
public class EnterpriseDO implements Serializable {

    private static final long serialVersionUID=1L;

    /**
     * 企业id，主键非自增，使用雪花算法生成
     */
    @TableId(value = "enterprise_id",type = IdType.ASSIGN_ID)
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
     * 域名列表，逗号分隔
     */
    private String domainName;

    /**
     * 是否为平台端账号，0否1是
     */
    private Integer platformFlag;

    /**
     * 类型 1非网络货运平台企业 2网络货运平台企业
     */
    private Integer type;

    /**
     * 企业访问密钥，由管理端录入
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
     * 省份编码
     */
    private String province;

    /**
     * 省份名称
     */
    private String provinceName;

    /**
     * 城市编码
     */
    private String city;

    /**
     * 城市名称
     */
    private String cityName;

    /**
     * 区县编码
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
     * 营业执照，存储 t_file.file_key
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
     * 禁用状态 0启用 1禁用
     */
    private Integer disabledFlag;

    /**
     * 删除状态 0未删除 1已删除
     */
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
     *创建时间，插入时由 MyBatisInit 的 MetaObjectHandler 填充
     */
    @TableField (fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间，插入和更新时由 MyBatisInit 的 MetaObjectHandler 填充
     */
    @TableField (fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
