package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.FieldFill;
import com.baomidou.mybatisplus.annotation.IdType;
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
 * 运单路线地点信息
 * 对应数据库表 t_waybill_path
 * </p>
 *
 * @author mie
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_waybill_path")
public class WaybillPathDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 路线地点ID
     */
    @TableId(value = "waybill_path_id", type = IdType.ASSIGN_ID)
    private Long waybillPathId;

    /**
     * 运单ID
     * t_waybill_path.waybill_id 为 varchar(100)，故使用 String
     */
    private String waybillId;

    /**
     * 路线类型：1-提箱地点，2-装货地点，3-卸货地点，4-还箱地点
     */
    private Integer type;

    /**
     * 省份
     */
    private String province;

    /**
     * 省份名称
     */
    private String provinceName;

    /**
     * 市
     */
    private String city;

    /**
     * 城市名称
     */
    private String cityName;

    /**
     * 区县
     */
    private String district;

    /**
     * 区县名称
     */
    private String districtName;

    /**
     * 详细地址
     */
    private String address;

    /**
     * 联系人
     */
    private String contactName;

    /**
     * 联系电话
     */
    private String contactPhone;

    /**
     * 经度
     */
    private BigDecimal longitude;

    /**
     * 纬度
     */
    private BigDecimal latitude;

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
