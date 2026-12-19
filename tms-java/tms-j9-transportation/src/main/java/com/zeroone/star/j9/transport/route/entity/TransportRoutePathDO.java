package com.zeroone.star.j9.transport.route.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 运输路线地点数据对象
 */
@Getter
@Setter
@TableName("t_transport_route_path")
public class TransportRoutePathDO implements Serializable {

    /** 路线地点 ID */
    @TableId("transport_route_path_id")
    private Long transportRoutePathId;

    /** 所属运输路线 ID */
    @TableField("transport_route_id")
    private Long transportRouteId;

    /** 地点类型，1 提箱、2 装货、3 卸货、4 还箱 */
    @TableField("type")
    private Integer type;

    /** 省份编码 */
    @TableField("province")
    private String province;

    /** 省份名称 */
    @TableField("province_name")
    private String provinceName;

    /** 城市编码 */
    @TableField("city")
    private String city;

    /** 城市名称 */
    @TableField("city_name")
    private String cityName;

    /** 区县编码 */
    @TableField("district")
    private String district;

    /** 区县名称 */
    @TableField("district_name")
    private String districtName;

    /** 详细地址 */
    @TableField("address")
    private String address;

    /** 联系人 */
    @TableField("contact_name")
    private String contactName;

    /** 联系电话 */
    @TableField("contact_phone")
    private String contactPhone;

    /** 更新时间 */
    @TableField("update_time")
    private LocalDateTime updateTime;

    /** 创建时间 */
    @TableField("create_time")
    private LocalDateTime createTime;
}
