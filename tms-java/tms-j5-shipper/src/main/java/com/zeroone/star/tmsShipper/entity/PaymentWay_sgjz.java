package com.zeroone.star.tmsShipper.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 货主支付方式
 * </p>
 *
 * @author 闪光炸鸡
 * @since 2026-11-21
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_payment_way")
public class PaymentWay_sgjz implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId("payment_way_id")
    private Long paymentWayId;

    private Long shipperId;

    private Integer paymentType;

    private String bankName;

    private String bankBranchName;

    private String accountName;

    private String accountNumber;

    private String payImage;

    private String receiveImage;

    private Integer publicAccountFlag;

    private String attachment;

    private Integer defaultFlag;

    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
