package com.zeroone.star.j8.receivable.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 收款单-邮寄信息
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
@Getter
@Setter
@ToString
@TableName("t_receive_order_mail_address")
public class TReceiveOrderMailAddress implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 唯一ID，主键列名为 id（不是 receive_order_mail_address_id）
     */
    @TableId(value = "id", type = IdType.ASSIGN_ID)
    private Long id;

    /**
     * 收款单ID
     */
    private Long receiveOrderId;

    /**
     * 收件人
     */
    private String receivePerson;

    /**
     * 收件人电话
     */
    private String receivePersonPhone;

    /**
     * 省份
     */
    private Integer receiveProvinceCode;

    /**
     * 省份名称
     */
    private String receiveProvinceName;

    /**
     * 市
     */
    private Integer receiveCityCode;

    /**
     * 城市名
     */
    private String receiveCityName;

    /**
     * 区县
     */
    private Integer receiveDistrictCode;

    /**
     * 区县名
     */
    private String receiveDistrictName;

    /**
     * 详细地址
     */
    private String receiveAddress;

    /**
     * 邮箱
     */
    private String email;

    @TableField(fill = FieldFill.INSERT)
    private LocalDateTime createTime;

    @TableField(fill = FieldFill.INSERT_UPDATE)
    private LocalDateTime updateTime;
}
