package com.zeroone.star.tmsShipper.entity.zzh;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Data;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 货主收付款方式（j5-zzh 自有副本，不依赖其他组员实体）。
 *
 * @author j5-zzh
 */
@Data
@TableName("t_shipper_payment_way")
public class PaymentWay_zzh implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId(value = "payment_way_id", type = IdType.ASSIGN_ID)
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
