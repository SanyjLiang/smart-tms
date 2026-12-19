package com.zeroone.star.j9.transport.route.entity;

import com.baomidou.mybatisplus.annotation.TableField;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;
import java.util.List;

/**
 * 运输路线数据对象
 */
@Getter
@Setter
@TableName("t_transport_route")
public class TransportRouteDO implements Serializable {

    /** 运输路线 ID */
    @TableId("transport_route_id")
    private Long transportRouteId;

    /** 运输路线名称 */
    @TableField("transport_route_name")
    private String transportRouteName;

    /** 运输类型，1002998 为集装箱，1002996 为普货 */
    @TableField("transport_route_type")
    private Long transportRouteType;

    /** 所属企业 ID */
    @TableField("enterprise_id")
    private Long enterpriseId;

    /** 里程（千米） */
    @TableField("mileage")
    private BigDecimal mileage;

    /** 禁用状态 */
    @TableField("disabled_flag")
    private Boolean disabledFlag;

    /** 删除状态 */
    @TableField("deleted_flag")
    private Boolean deletedFlag;

    /** 创建人 ID */
    @TableField("create_user_id")
    private Long createUserId;

    /** 创建人姓名 */
    @TableField("create_user_name")
    private String createUserName;

    /** 更新时间 */
    @TableField("update_time")
    private LocalDateTime updateTime;

    /** 创建时间 */
    @TableField("create_time")
    private LocalDateTime createTime;

    @TableField(exist = false)
    private List<TransportRoutePathDO> pathList;
}
