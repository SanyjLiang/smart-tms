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
 * 货主收件地址
 * </p>
 *
 *
 * @author 闪光炸鸡
 * @since 2026-11-21
 */
@Getter
@Setter
@ToString
@TableName("t_shipper_mail_address")
public class MailAddress_sgzj implements Serializable {

    private static final long serialVersionUID = 1L;

    @TableId("mail_address_id")
    private Long mailAddressId;

    private Long shipperId;

    private String receivePerson;

    private String receivePersonPhone;

    private Integer receiveProvinceCode;

    private String receiveProvinceName;

    private Integer receiveCityCode;

    private String receiveCityName;

    private Integer receiveDistrictCode;

    private String receiveDistrictName;

    private String receiveAddress;

    private Integer defaultFlag;

    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
