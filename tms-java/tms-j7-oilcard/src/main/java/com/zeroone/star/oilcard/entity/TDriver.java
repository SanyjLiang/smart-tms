package com.zeroone.star.oilcard.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 司机表
 * </p>
 *
 * @author hahaha
 * @since 2026-11-30
 */
@Getter
@Setter
@ToString
@TableName("t_driver")
public class TDriver implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId("driver_id")
    private Long driverId;

    /**
     * 企业id
     */
    private Long enterpriseId;

    /**
     * 司机姓名
     */
    private String driverName;

    /**
     * 司机手机号
     */
    private String telephone;

    /**
     * 经营方式
     */
    private Byte businessMode;

    /**
     * 速记码
     */
    private String shorthandCode;

    /**
     * 紧急联系人姓名
     */
    private String emergencyContactName;

    /**
     * 紧急联系人手机号
     */
    private String emergencyContactPhone;

    /**
     * 家庭住址
     */
    private String homeAddress;

    /**
     * 照片
     */
    private String photo;

    /**
     * 民族
     */
    private String national;

    /**
     * 性别 0：女  1：男
     */
    private Boolean gender;

    /**
     * 出生日期
     */
    private LocalDateTime birthday;

    /**
     * 身份证号
     */
    private String drivingLicense;

    /**
     * 身份证国徽面图片
     */
    private String idCardFrontPic;

    /**
     * 身份证人像面图片
     */
    private String idCardBackPic;

    /**
     * 签证机关
     */
    private String issue;

    /**
     * 身份证是否长期有效  0否  1是
     */
    private Boolean idCardEndlessFlag;

    /**
     * 身份证有效期开始日期
     */
    private LocalDateTime idCardEffectiveStartDate;

    /**
     * 身份证有效期结束日期
     */
    private LocalDateTime idCardEffectiveEndDate;

    /**
     * 驾驶证号
     */
    private String drivingLicenseNo;

    /**
     * 驾驶证正本图
     */
    private String drivingLicenseFrontPic;

    /**
     * 驾驶证副本图
     */
    private String drivingLicenseBackPic;

    /**
     * 首次驾照签发日期
     */
    private LocalDateTime licenseFirstGetDate;

    /**
     * 驾驶证有效期自
     */
    private LocalDateTime validPeriodFrom;

    /**
     * 驾驶证有效期至
     */
    private LocalDateTime validPeriodTo;

    /**
     * 驾驶证是否长期有效 0否1是
     */
    private Boolean drivingLicenseEndlessFlag;

    /**
     * 驾驶证准驾车型
     */
    private String vehicleClass;

    /**
     * 驾驶证发证机关
     */
    private String issuingOrganizations;

    /**
     * 从业资格证图片
     */
    private String qualificationCertificatePic;

    /**
     * 从业资格证号
     */
    private String qualificationCertificate;

    /**
     * 从业资格证有效期自
     */
    private LocalDateTime qualificationCertificateStartDate;

    /**
     * 从业资格证有效期到
     */
    private LocalDateTime qualificationCertificateEndDate;

    /**
     * 负责人ID
     */
    private Long managerId;

    /**
     * 备注
     */
    private String remark;

    /**
     * 状态 1激活2禁用
     */
    private Integer status;

    /**
     * 审核状态 1待审核  2审核通过  3审核驳回
     */
    private Byte auditStatus;

    /**
     * 审核备注
     */
    private String auditRemark;

    /**
     * 身份证证到期状态(默认 0未到期  1已到期)
     */
    private Boolean idCardLicenseStatus;

    /**
     * 最后登录时间
     */
    private LocalDateTime lastLoginTime;

    /**
     * 删除状态
     */
    private Boolean deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    private String createUserName;

    /**
     * 创建人类型
     */
    private Byte createUserType;

    /**
     * 创建人类型描述
     */
    private String createUserTypeDesc;

    /**
     * 更新人ID
     */
    private Long updateUserId;

    private String updateUserName;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;
}
