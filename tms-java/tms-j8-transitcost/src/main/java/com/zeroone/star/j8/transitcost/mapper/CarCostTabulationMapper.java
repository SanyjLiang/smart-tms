package com.zeroone.star.j8.transitcost.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.entity.CarCostTabulation;
import com.zeroone.star.project.query.j8.transitcost.CostAuditQuery;
import com.zeroone.star.project.query.j8.transitcost.CostDailyQuery;
import com.zeroone.star.project.vo.j8.transitcost.CostAuditVO;
import com.zeroone.star.project.vo.j8.transitcost.CostDailyDetailExportVO;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 自有车-费用列表 Mapper 接口
 * </p>
 *
 * @author Violet Evergarden, changmeng
 * @since 2026-11-25
 */
public interface CarCostTabulationMapper extends BaseMapper<CarCostTabulation> {

    /**
     * 查询车辆流水表导出数据（费用日报组，按日期 + 车牌模糊过滤）
     *
     * @param q 查询条件（dailyDate 日期、vehicleNumber 车牌号）
     * @return 车辆流水明细列表
     */
    List<CostDailyDetailExportVO> selectVehicleFlowList(@Param("q") CostDailyQuery query);

    /**
     * 费用审核列表：条件 + 分页（企业隔离）
     *
     * @param page         分页对象
     * @param query        查询条件
     * @param enterpriseId 当前登录企业 ID
     * @return 分页结果
     */
    IPage<CostAuditVO> selectAuditPage(Page<CostAuditVO> page,
                                       @Param("query") CostAuditQuery query,
                                       @Param("enterpriseId") Long enterpriseId);
}
