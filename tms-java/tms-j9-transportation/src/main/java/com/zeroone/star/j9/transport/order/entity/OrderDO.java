package com.zeroone.star.j9.transport.order.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/**
 * <p>描述：订单表 DO（对应 t_order）</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author jager
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_order")
public class OrderDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /*主键ID*/
    @TableId(type = IdType.ASSIGN_ID)
    private Long orderId;

    /**订单编号
     *
     */
    private String orderNo;

    /**
     * 货主ID */
    private Long shipperId;

    /**
     * 企业ID */
    private Long enterpriseId;

    /**
     * 网络货运平台高公司 */
    private Long nftEnterpriseId;

    /**
     * 订单类型：1-普通 2-网络货运 3-安联 */
    private Integer orderType;

    /**
     * 是否分段运输 */
    private Boolean splitTransportFlag;

    /**
     * 调度员 */
    private Long scheduleId;

    /**
     * 所属区域 */
    private String areaId;

    /**
     *  运输类型：1002998-集装箱 1002996-普货 */
    private Integer businessTypeCode;

    /**
     * 业务类型 */
    private Long containerBusinessTypeId;

    /**
     *  柜型 */
    private Long cabinetId;

    /**
     * 距离 */
    private Long distance;

    /**
     * 状态：50-运输中 60-已完成 70-已取消 */
    private Integer status;

    /**
     * 提箱地点 */
    private String containerLocation;

    /**
     * 装货地点 */
    private String placingLocation;

    /**
     * 卸货地点 */
    private String unloadingLocation;

    /**
     * 还箱地点 */
    private String returnContainerLocation;

    /**
     *  运输路线ID */
    private Long transportRouteId;

    /**
     * 单趟应收金额 */
    private BigDecimal singleTripReceiveAmount;

    /**
     * 单趟应付金额 */
    private BigDecimal singleTripFreightAmount;

    /**
     * 分配状态（0-未分配 1-已分配） */
    private Boolean scheduleFlag;

    /**
     * 税点 */
    private BigDecimal taxPoint;

    /**
     * 装货时间 */
    private LocalDateTime loadTime;

    /**
     * 卸货时间 */
    private LocalDateTime unloadTime;

    /**
     * 最迟装货时间 */
    private LocalDateTime latestPackingTime;

    /**
     *  备注 */
    private String remark;

    /**
     * 客户联系人 */
    private String shipperContact;

    /**
     *  客户订单号 */
    private String shipperOrderNumber;

    /**
     * 业务负责人 */
    private Long managerId;

    /**
     * 删除状态（0-未删除 1-已删除） */
    @TableLogic
    private Boolean deletedFlag;

    /**
     *  创建人ID */
    private Long createUserId;

    /**
     * 创建人名称 */
    private String createUserName;

    /**
     * 更新人ID */
    private Long updateUserId;

    /**
     * 更新时间 */
    private LocalDateTime updateTime;

    /**
     *  创建时间 */
    private LocalDateTime createTime;
}
