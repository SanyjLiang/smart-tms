package com.zeroone.star.j8.receivable.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>
 * 货主
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_shipper")
public class TShipper implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * id
     */
    @TableId("shipper_id")
    private Long shipperId;

    /**
     * 所属公司ID
     */
    private Long enterpriseId;

    /**
     * 往来单位性质，0企业 1个人
     */
    private Byte shipperNature;

    /**
     * 货主名称
     */
    private String consignor;

    /**
     * 简称
     */
    private String shortName;

    /**
     * 往来机构电话
     */
    private String shipperPhone;

    private String accessKey;

    /**
     * 标签
     */
    private Byte tagType;

    /**
     * 等级
     */
    private Byte grade;

    /**
     * 传真
     */
    private String fax;

    /**
     * 社会信用统一代码
     */
    private String consignorId;

    /**
     * 社会信用统一代码图片
     */
    private String consignorImage;

    /**
     * 法人
     */
    private String legalPersonName;

    /**
     * 法人身份证号
     */
    private String legalPersonIdNumber;

    /**
     * 法人电话
     */
    private String legalPersonPhone;

    /**
     * 负责人id
     */
    private Long managerId;

    /**
     * 客服ID
     */
    private Long customerServiceId;

    /**
     * 所在地区
     */
    private String area;

    /**
     * 是否需要开票
     */
    private Byte makeInvoiceFlag;

    /**
     * 税点
     */
    private BigDecimal taxPoint;

    /**
     * 是否扣税
     */
    private Byte deductTaxFlag;

    /**
     * 扣税比例
     */
    private BigDecimal deductTaxRatio;

    /**
     * 账期
     */
    private Integer accountPeriod;

    /**
     * 详细地址
     */
    private String address;

    /**
     * 备注
     */
    private String remark;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 校验状态
     */
    private Byte verifyFlag;

    /**
     * 审核状态
     */
    private Integer auditStatus;

    /**
     * 备注
     */
    private String auditRemark;

    /**
     * 助记码
     */
    private String mnemonicCode;

    /**
     * 禁用状态
     */
    private Byte disableFlag;

    /**
     * 删除状态
     */
    private Byte deletedFlag;

    /**
     * 创建人id
     */
    private Long createUserId;

    private String createUserName;

    /**
     * 创建时间
     */
    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
