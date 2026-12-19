package com.zeroone.star.statistics.entity;

import java.math.BigDecimal;
import com.baomidou.mybatisplus.annotation.TableName;
import com.baomidou.mybatisplus.annotation.IdType;
import java.time.LocalDateTime;
import com.baomidou.mybatisplus.annotation.TableId;
import java.io.Serializable;
import lombok.Data;
import lombok.EqualsAndHashCode;
import lombok.experimental.Accessors;

/**
 * <p>
 * 收款单
 * </p>
 *
 * @author xiaohan
 * @since 2026-11-25
 */
@Data
@EqualsAndHashCode(callSuper = false)
@Accessors(chain = true)
@TableName("t_receive_order")
public class ReceiveOrder implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 收款单ID
     */
    @TableId(value = "receive_order_id", type = IdType.AUTO)
    private Long receiveOrderId;

    /**
     * 收款单号
     */
    private String receiveOrderNumber;

    /**
     * 货主ID
     */
    private Long shipperId;

    /**
     * 订单所属公司
     */
    private Long enterpriseId;

    /**
     * 是否需要开票
     */
    private Boolean makeInvoiceFlag;

    /**
     * 总金额
     */
    private BigDecimal totalAmount;

    /**
     * 税点
     */
    private BigDecimal taxPoint;

    /**
     * 备注
     */
    private String remark;

    /**
     * 账期
     */
    private LocalDateTime accountPeriodDate;

    /**
     * 对账状态，默认1
     */
    private Integer checkStatus;

    /**
     * 对账人
     */
    private Long checkUserId;

    /**
     * 对账人名称
     */
    private String checkUserName;

    /**
     * 对账凭证
     */
    private String checkAttachment;

    /**
     * 对账备注
     */
    private String checkRemark;

    /**
     * 对账时间
     */
    private LocalDateTime checkTime;

    /**
     * 开票状态，默认1
     */
    private Integer invoiceStatus;

    /**
     * 核销状态：默认0
     */
    private Integer verificationFlag;

    /**
     * 上传对账单附件
     */
    private String billAttachment;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 业务日期，账单月份
     */
    private LocalDateTime businessDate;

    /**
     * 删除状态
     */
    private Boolean deletedFlag;

    /**
     * 创建人
     */
    private Long createUserId;

    /**
     * 创建人
     */
    private String createUserName;

    /**
     * 更新人
     */
    private Long updateUserId;

    /**
     * 版本号
     */
    private Long updateVersion;

    private LocalDateTime createTime;

    private LocalDateTime updateTime;


}
