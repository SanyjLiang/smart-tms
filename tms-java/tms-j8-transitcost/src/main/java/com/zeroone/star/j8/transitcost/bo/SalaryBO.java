package com.zeroone.star.j8.transitcost.bo;

import com.baomidou.mybatisplus.annotation.TableField;
import com.zeroone.star.j8.transitcost.entity.CarCostBasicInfoDO;
import lombok.Data;
import lombok.EqualsAndHashCode;

/**
 * <p>
 * 工资业务对象：完整工资记录 + 运单号定位字段（服务层与列表查询共用）
 * </p>
 *
 * @author 七洛1037
 * @since 2026-11-23
 */
@Data
@EqualsAndHashCode(callSuper = true)
public class SalaryBO extends CarCostBasicInfoDO {

    /**
     * 运单号（业务定位字段，非表列）
     */
    @TableField(exist = false)
    private String waybillNumber;

    /**
     * 箱号（JOIN t_waybill 带出，非表列）
     */
    @TableField(exist = false)
    private String boxNum;

    /**
     * 司机姓名（JOIN t_driver 带出，非表列）
     */
    @TableField(exist = false)
    private String driver;

    /**
     * 车牌号（JOIN t_vehicle 带出，非表列）
     */
    @TableField(exist = false)
    private String vehicle;
}
