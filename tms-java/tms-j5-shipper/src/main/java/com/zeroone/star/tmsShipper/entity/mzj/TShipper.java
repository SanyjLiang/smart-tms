package com.zeroone.star.tmsShipper.entity.mzj;

import com.baomidou.mybatisplus.annotation.FieldFill;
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
 * 描述：货主 t_shipper
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */
@Getter
@Setter
@ToString
@TableName("t_shipper")
public class TShipper implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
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
    private Integer shipperNature;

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

    /**
     * 访问密钥
     */
    private String accessKey;

    /**
     * 标签
     */
    private Integer tagType;

    /**
     * 等级
     */
    private Integer grade;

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
     * 是否需要开票: 0否 1是
     */
    private Integer makeInvoiceFlag;

    /**
     * 税点
     */
    private BigDecimal taxPoint;

    /**
     * 是否扣税: 0否 1是
     */
    private Integer deductTaxFlag;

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
     * 校验状态: 0待校验 1已校验
     */
    private Integer verifyFlag;

    /**
     * 审核状态
     */
    private Integer auditStatus;

    /**
     * 审核备注
     */
    private String auditRemark;

    /**
     * 助记码
     */
    private String mnemonicCode;

    /**
     * 禁用状态: 0正常 1禁用
     */
    private Integer disableFlag;

    /**
     * 删除状态: 0否 1是
     */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /**
     * 创建人id
     */
    private Long createUserId;

    /**
     * 创建人姓名
     */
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
