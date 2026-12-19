package com.zeroone.star.login.entity.driver;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 司机实体，对应 t_driver 表。
 */
@Data
@TableName("t_driver")
public class Driver implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "driver_id", type = IdType.INPUT)
    private Long driverId;
    private Long enterpriseId;
    private String driverName;
    private String telephone;
    private Integer businessMode;
    private String shorthandCode;
    private String emergencyContactName;
    private String emergencyContactPhone;
    private String homeAddress;
    private String photo;
    private String national;
    private Integer gender;
    private LocalDateTime birthday;
    private String drivingLicense;
    private String idCardFrontPic;
    private String idCardBackPic;
    private String issue;
    private Integer idCardEndlessFlag;
    private LocalDateTime idCardEffectiveStartDate;
    private LocalDateTime idCardEffectiveEndDate;
    private String drivingLicenseNo;
    private String drivingLicenseFrontPic;
    private String drivingLicenseBackPic;
    private LocalDateTime licenseFirstGetDate;
    private LocalDateTime validPeriodFrom;
    private LocalDateTime validPeriodTo;
    private Integer drivingLicenseEndlessFlag;
    private String vehicleClass;
    private String issuingOrganizations;
    private String qualificationCertificatePic;
    private String qualificationCertificate;
    private LocalDateTime qualificationCertificateStartDate;
    private LocalDateTime qualificationCertificateEndDate;
    private Long managerId;
    private String remark;
    private Integer status;
    private Integer auditStatus;
    private String auditRemark;
    private Integer idCardLicenseStatus;
    private LocalDateTime lastLoginTime;
    private Integer deletedFlag;
    private Long createUserId;
    private String createUserName;
    private Integer createUserType;
    private String createUserTypeDesc;
    private Long updateUserId;
    private String updateUserName;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
