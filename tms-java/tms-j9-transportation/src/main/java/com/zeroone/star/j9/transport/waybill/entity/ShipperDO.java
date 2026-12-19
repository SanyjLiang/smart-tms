package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * 货主表数据对象。
 */
@Getter
@Setter
@TableName("t_shipper")
public class ShipperDO {
    @TableId("shipper_id")
    private Long shipperId;
    private Long enterpriseId;
    private Integer shipperNature;
    private String consignor;
    private String shortName;
    private String shipperPhone;
    private String accessKey;
    private Integer tagType;
    private Integer grade;
    private String fax;
    private String consignorId;
    private String consignorImage;
    private String legalPersonName;
    private String legalPersonIdNumber;
    private String legalPersonPhone;
    private Long managerId;
    private Long customerServiceId;
    private String area;
    private Boolean makeInvoiceFlag;
    private BigDecimal taxPoint;
    private Boolean deductTaxFlag;
    private BigDecimal deductTaxRatio;
    private Integer accountPeriod;
    private String address;
    private String remark;
    private String attachment;
    private Boolean verifyFlag;
    private Integer auditStatus;
    private String auditRemark;
    private String mnemonicCode;
    private Boolean disableFlag;
    private Boolean deletedFlag;
    private Long createUserId;
    private String createUserName;
    private LocalDateTime createTime;
    private LocalDateTime updateTime;
}
