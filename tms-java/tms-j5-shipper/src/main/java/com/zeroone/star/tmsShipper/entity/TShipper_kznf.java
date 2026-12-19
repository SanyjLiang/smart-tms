package com.zeroone.star.tmsShipper.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：货主主表 t_shipper
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j5-kznf
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_shipper")
public class TShipper_kznf implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "shipper_id", type = IdType.ASSIGN_ID)
    private Long shipperId;

    private Long enterpriseId;

    /** 往来单位性质：0企业 1个人 */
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

    private Integer makeInvoiceFlag;

    private BigDecimal taxPoint;

    private Integer deductTaxFlag;

    private BigDecimal deductTaxRatio;

    private Integer accountPeriod;

    private String address;

    private String remark;

    private String attachment;

    private Integer verifyFlag;

    /** 审核状态：1待审核 2审核通过 3审核驳回；DDL 为 NOT NULL 且无默认值 */
    private Integer auditStatus;

    private String auditRemark;

    private String mnemonicCode;

    private Integer disableFlag;

    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    private Long createUserId;

    private String createUserName;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
