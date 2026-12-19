package com.zeroone.star.bizoffice.entity.enterprise.invoice;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA发票信息
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 林幼兮
 * @version 1.0.0
 */
@Data
@TableName("t_oa_invoice")
public class OaInvoiceDO implements Serializable {

    /**
     * 发票信息ID，由 MyBatis-Plus 雪花算法生成（库表未自增）
     */
    @TableId(value = "invoice_id", type = IdType.ASSIGN_ID)
    private Long invoiceId;

    /**
     * 开票抬头
     */
    private String invoiceHeads;

    /**
     * 纳税人识别号
     */
    private String taxpayerIdentificationNumber;

    /**
     * 银行账户
     */
    private String accountNumber;

    /**
     * 开户行
     */
    private String bankName;

    /**
     * 备注
     */
    private String remark;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 禁用状态
     */
    private Boolean disabledFlag;

    /**
     * 删除状态
     */
    @TableLogic
    private Boolean deletedFlag;

    /**
     * 创建人ID
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;

    /**
     * 更新时间
     */
    private LocalDateTime updateTime;
}