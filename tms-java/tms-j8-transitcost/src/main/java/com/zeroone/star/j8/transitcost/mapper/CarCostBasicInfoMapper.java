package com.zeroone.star.j8.transitcost.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.bo.SalaryBO;
import com.zeroone.star.j8.transitcost.bo.WaybillCheckBO;
import com.zeroone.star.j8.transitcost.entity.CarCostBasicInfoDO;
import com.zeroone.star.project.query.j8.transitcost.SalaryQuery;
import com.zeroone.star.project.vo.j8.transitcost.WeeklyCostDetailVO;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 自有车-基本信息 Mapper 接口（含工资填报 + 费用周报相关查询）
 * </p>
 * <p>
 * 说明：费用周报的明细为"多来源 Java 合并"模式，本接口按数据来源拆分查询，
 * 每个查询只返回部分填充的 WeeklyCostDetailVO，由 Service 层按 waybillId / 行类型组装合并。
 * </p>
 *
 * @author 七洛1037, Violet Evergarden
 * @since 2026-11-23
 */
public interface CarCostBasicInfoMapper extends BaseMapper<CarCostBasicInfoDO> {

    // ==================== 工资填报（七洛1037）====================

    /**
     * 条件+分页查询工资列表（JOIN 运单/车辆/司机带出展示字段，企业隔离）
     * @param page 分页对象
     * @param query 查询条件
     * @param enterpriseId 当前登录企业id
     * @return 分页结果
     */
    Page<SalaryBO> selectSalaryPage(Page<SalaryBO> page, @Param("query") SalaryQuery query, @Param("enterpriseId") Long enterpriseId);

    /**
     * 按运单号查询运单校验信息（存在性/企业归属/状态）
     * @param waybillNumber 运单号
     * @return 运单校验信息；运单不存在时返回 null
     */
    WaybillCheckBO selectWaybillForCheck(@Param("waybillNumber") String waybillNumber);

    // ==================== 费用周报（Violet Evergarden）====================

    /**
     * 查询自有车车辆ID列表（business_mode = 0 内部管理/自营）
     */
    List<Long> selectSelfVehicleIds();

    /**
     * 查询周期内的运单行（明细主行，每运单一条）
     */
    List<WeeklyCostDetailVO> selectWaybillRows(@Param("vehicleIds") List<Long> vehicleIds,
                                               @Param("startDate") String startDate,
                                               @Param("endDate") String endDate);

    /**
     * 按运单ID查询里程/油耗/工资（basic_info）
     */
    List<WeeklyCostDetailVO> selectBasicInfoRows(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 按运单ID汇总现金支出（仅审核通过）
     */
    List<WeeklyCostDetailVO> sumCashPayByWaybillIds(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 按运单ID汇总专卡油费（fuel_type = 1，仅审核通过）
     */
    List<WeeklyCostDetailVO> sumSpecialOilByWaybillIds(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 按运单ID汇总普卡油费（fuel_type = 2，仅审核通过）
     */
    List<WeeklyCostDetailVO> sumOrdinaryOilByWaybillIds(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 按运单ID汇总ETC支出（仅审核通过）
     */
    List<WeeklyCostDetailVO> sumEtcByWaybillIds(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 按运单ID汇总尿素支出（仅审核通过）
     */
    List<WeeklyCostDetailVO> sumUreaByWaybillIds(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 查询周期内的维修记录行（金额 = 维修内容明细合计）
     */
    List<WeeklyCostDetailVO> selectRepairRows(@Param("vehicleIds") List<Long> vehicleIds,
                                              @Param("startDate") String startDate,
                                              @Param("endDate") String endDate);

    /**
     * 查询周期内的保养记录行（金额 = 保养内容明细合计）
     */
    List<WeeklyCostDetailVO> selectMaintenanceRows(@Param("vehicleIds") List<Long> vehicleIds,
                                                   @Param("startDate") String startDate,
                                                   @Param("endDate") String endDate);

    /**
     * 查询周期内的保险记录行
     */
    List<WeeklyCostDetailVO> selectInsuranceRows(@Param("vehicleIds") List<Long> vehicleIds,
                                                 @Param("startDate") String startDate,
                                                 @Param("endDate") String endDate);

    /**
     * 查询周期内的审车记录行
     */
    List<WeeklyCostDetailVO> selectReviewRows(@Param("vehicleIds") List<Long> vehicleIds,
                                              @Param("startDate") String startDate,
                                              @Param("endDate") String endDate);

    // ==================== 接口 A：周报按车辆聚合 ====================

    /**
     * 查询自有车列表（vehicleId + 车牌号，business_mode = 0）
     */
    List<WeeklyCostDetailVO> selectSelfVehicleList();

    /**
     * 按车辆汇总里程/油耗/工资（basic_info，按运单业务日期过滤）
     */
    List<WeeklyCostDetailVO> sumBasicInfoByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                   @Param("startDate") String startDate,
                                                   @Param("endDate") String endDate);

    /**
     * 按车辆汇总应收运费（运单 business_date 过滤）
     */
    List<WeeklyCostDetailVO> sumWaybillByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                 @Param("startDate") String startDate,
                                                 @Param("endDate") String endDate);

    /**
     * 按车辆汇总现金支出（仅审核通过）
     */
    List<WeeklyCostDetailVO> sumCashPayByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                 @Param("startDate") String startDate,
                                                 @Param("endDate") String endDate);

    /**
     * 按车辆汇总专卡油费（fuel_type = 1，仅审核通过）
     */
    List<WeeklyCostDetailVO> sumSpecialOilByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                    @Param("startDate") String startDate,
                                                    @Param("endDate") String endDate);

    /**
     * 按车辆汇总普卡油费（fuel_type = 2，仅审核通过）
     */
    List<WeeklyCostDetailVO> sumOrdinaryOilByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                     @Param("startDate") String startDate,
                                                     @Param("endDate") String endDate);

    /**
     * 按车辆汇总ETC支出（仅审核通过）
     */
    List<WeeklyCostDetailVO> sumEtcByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                             @Param("startDate") String startDate,
                                             @Param("endDate") String endDate);

    /**
     * 按车辆汇总尿素支出（仅审核通过）
     */
    List<WeeklyCostDetailVO> sumUreaByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                              @Param("startDate") String startDate,
                                              @Param("endDate") String endDate);

    /**
     * 按车辆汇总维修费用（内容明细合计，repair_date 过滤）
     */
    List<WeeklyCostDetailVO> sumRepairByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                @Param("startDate") String startDate,
                                                @Param("endDate") String endDate);

    /**
     * 按车辆汇总保养费用（内容明细合计，maintenance_date 过滤）
     */
    List<WeeklyCostDetailVO> sumMaintenanceByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                     @Param("startDate") String startDate,
                                                     @Param("endDate") String endDate);

    /**
     * 按车辆汇总保险费用（create_time 过滤）
     */
    List<WeeklyCostDetailVO> sumInsuranceByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                   @Param("startDate") String startDate,
                                                   @Param("endDate") String endDate);

    /**
     * 按车辆汇总审车费用（review_date 过滤）
     */
    List<WeeklyCostDetailVO> sumReviewByVehicle(@Param("vehicleIds") List<Long> vehicleIds,
                                                @Param("startDate") String startDate,
                                                @Param("endDate") String endDate);
}
