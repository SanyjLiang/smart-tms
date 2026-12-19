package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * 车辆表数据对象。
 */
@Getter
@Setter
@TableName("t_vehicle")
public class VehicleDO {
    @TableId("vehicle_id")
    private Long vehicleId;
    private Long enterpriseId;
    private Integer businessMode;
    private String shorthand;
    private String vehicleNumber;
    private Long province;
    private String provinceName;
    private Long city;
    private String cityName;
    private Long district;
    private String districtName;
    private Integer vehiclePlateColorCode;
    private String vehicleType;
    private BigDecimal grossMass;
    private BigDecimal vehicleTonnage;
    private BigDecimal curbWeight;
    private BigDecimal tractionWeight;
    private String gabarite;
    private String owner;
    private Integer ownerType;
    private String vin;
    private String licenseNo;
    private String nature;
    private String engineNumber;
    private String vehicleRegistrationCertificateNo;
    private String vehicleEnergyType;
    private Long bracketId;
    private String drivingLicenseAttachment;
    private String issuingOrganizations;
    private LocalDateTime registerDate;
    private LocalDateTime issueDate;
    private LocalDateTime expireDate;
    private String drivingLicenseEctypeAttachment;
    private String roadTransportCertificateNumber;
    private String roadTransportCertificateAttachment;
    private String roadTransportBusinessLicenseNumber;
    private LocalDateTime roadTransportCertificateExpireDate;
    private LocalDateTime roadTransportCertificateStartDate;
    private LocalDateTime vehicleAuditExpireDate;
    private String relyEnterpriseName;
    private String relyEnterpriseAttachment;
    private LocalDateTime relyEnterpriseExpireDate;
    private String relyEnterpriseBusinessLicenseAttachment;
    private String relyEnterpriseUnifiedSocialCreditCode;
    private String relyEnterpriseRoadTransportBusinessLicenseNumber;
    private String relyEnterpriseRoadTransportBusinessLicenseAttachment;
    private LocalDateTime relyEnterpriseRoadTransportBusinessLicenseIssueDate;
    private LocalDateTime relyEnterpriseRoadTransportBusinessLicenseExpireDate;
    private Long managerId;
    private String model;
    private String receiveUserName;
    private String receiveBankName;
    private String receiveBankNo;
    private String remark;
    private String auditRemark;
    private Integer auditStatus;
    private Boolean disabledFlag;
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
