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
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：货主支付方式 t_shipper_payment_way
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
@TableName("t_shipper_payment_way")
public class TShipperPaymentWay implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 主键ID
     */
    @TableId("payment_way_id")
    private Long paymentWayId;

    /**
     * 货主id
     */
    private Long shipperId;

    /**
     * 支付方式
     */
    private Integer paymentType;

    /**
     * 银行名称
     */
    private String bankName;

    /**
     * 开户支行名称
     */
    private String bankBranchName;

    /**
     * 账户名
     */
    private String accountName;

    /**
     * 账号
     */
    private String accountNumber;

    /**
     * 付款二维码等图片信息
     */
    private String payImage;

    /**
     * 收款二维码等图片信息
     */
    private String receiveImage;

    /**
     * 是否为公户：0否 1是
     */
    private Integer publicAccountFlag;

    /**
     * 附件
     */
    private String attachment;

    /**
     * 是否默认：0否 1是
     */
    private Integer defaultFlag;

    /**
     * 删除状态：0否 1是
     */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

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
