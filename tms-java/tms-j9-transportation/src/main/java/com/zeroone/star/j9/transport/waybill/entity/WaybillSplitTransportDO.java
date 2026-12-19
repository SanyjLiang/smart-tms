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
import java.time.LocalDateTime;

/**
 * <p>
 * 运单分段运输地点信息
 * 对应数据库表 t_waybill_split_transport
 * </p>
 *
 * @author mie
 * @since 2026-11-25
 */
@Getter
@Setter
@ToString
@TableName("t_waybill_split_transport")
public class WaybillSplitTransportDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 分段运输ID
     */
    @TableId(value = "split_transport_id", type = IdType.ASSIGN_ID)
    private Long splitTransportId;

    /**
     * 运单ID
     */
    private Long waybillId;

    /**
     * 司机ID
     */
    private Long driverId;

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
