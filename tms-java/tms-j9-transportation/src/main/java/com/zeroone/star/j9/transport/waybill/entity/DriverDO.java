package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.time.LocalDateTime;

/**
 * 司机表数据对象。
 */
@Getter
@Setter
@TableName("t_driver")
public class DriverDO {
    @TableId("driver_id")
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
    private Boolean idCardEndlessFlag;
    private LocalDateTime idCardEffectiveStartDate;
    private LocalDateTime idCardEffectiveEndDate;
    private String drivingLicenseNo;
    private String drivingLicenseFrontPic;
    private String drivingLicenseBackPic;
    private LocalDateTime licenseFirstGetDate;
    private LocalDateTime validPeriodFrom;
    private LocalDateTime validPeriodTo;
    private Boolean drivingLicenseEndlessFlag;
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
    private Boolean deletedFlag;
    private Long createUserId;
    private String createUserName;
    private Integer createUserType;
    private String createUserTypeDesc;
    private Long updateUserId;
    private String updateUserName;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
