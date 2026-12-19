package com.zeroone.star.j8.transitcost.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j8.transitcost.WeeklyCostQuery;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostDetailVO;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostVO;

import java.util.List;

/**
 * <p>
 * 描述：费用周报业务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author Violet Evergarden
 * @since 2026-11-25
 */
public interface IWeeklyCostService {

    /**
     * 查询单辆车周度费用明细（混合流水：运单费用行 + 维修/保养/保险/审车费用行）
     *
     * @param query 查询条件（vehicleId 必填 + startDate/endDate 周日期范围）
     * @return 明细列表（按费用日期排序）
     */
    List<WeeklyCostDetailVO> queryDetail(WeeklyCostQuery query);

    /**
     * 获取费用周报列表（按车辆聚合，条件 + 分页）
     *
     * @param query 查询条件（vehicleId 可选，不传统计所有自有车；startDate/endDate 必填）
     * @return 分页的周报列表（每辆车一行，28 个统计字段）
     */
    PageDTO<WeeklyCostVO> queryPage(WeeklyCostQuery query);

    /**
     * 查询周报全量数据（导出用，不分页）
     *
     * @param query 查询条件
     * @return 周报列表（每辆车一行）
     */
    List<WeeklyCostVO> queryAll(WeeklyCostQuery query);
}
