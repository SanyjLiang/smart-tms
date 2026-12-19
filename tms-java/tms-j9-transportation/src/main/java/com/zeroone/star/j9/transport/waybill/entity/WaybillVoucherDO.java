package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.IdType;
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
 * 运单-凭证
 * 对应数据库表 t_waybill_voucher
 * </p>
 *
 * @author lizhiyuan
 * @since 2026-11-26
 */
@Getter
@Setter
@ToString
@TableName("t_waybill_voucher")
public class WaybillVoucherDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 凭证ID。 */
    @TableId(value = "waybill_voucher_id", type = IdType.ASSIGN_ID)
    private Long waybillVoucherId;

    /** 运单ID。 */
    private Long waybillId;

    /** 凭证类型：1装货、2卸货。 */
    private Integer type;

    /** 凭证附件。 */
    private String attachment;

    /** 人车合影。 */
    private String sceneAttachment;

    /** 磅单。 */
    private String poundListAttachment;

    /** 位置。 */
    private String location;

    /** 经度。 */
    private BigDecimal longitude;

    /** 纬度。 */
    private BigDecimal latitude;

    /** 地区code。 */
    private String adcode;

    /** 创建人ID。 */
    private Long createUserId;

    /** 创建人名称。 */
    private String createUserName;

    /** 创建人类型。 */
    private Integer createUserType;

    /** 创建人类型描述。 */
    private String createUserTypeDesc;

    /** 创建时间。 */
    private LocalDateTime createTime;
}