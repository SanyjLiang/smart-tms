package com.zeroone.star.project.j10;

import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.project.query.j10.sale.SalesReceiveQuery;
import com.zeroone.star.project.query.j10.sale.SalesTargetQuery;
import com.zeroone.star.project.vo.j10.sale.SalesReceiveVO;
import com.zeroone.star.project.vo.j10.sale.SalesTargetVO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.customer.*;
import com.zeroone.star.project.query.j10.customer_service.CustomerWaybillCountPageQuery;
import com.zeroone.star.project.query.j10.customer_service.cost.customerServiceCostQuery;
import com.zeroone.star.project.query.j10.customer.CustomerNewQuery;
import com.zeroone.star.project.query.j10.customer.CustomerOrderFilterQuery;
import com.zeroone.star.project.query.j10.customer.CustomerOrderQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowPageQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowSummaryQuery;
import com.zeroone.star.project.query.j10.operation.OilCardRatePageQuery;
import com.zeroone.star.project.query.j10.operation.VehicleWaybillStatisticsPageQuery;
import com.zeroone.star.project.query.j10.sale.SaleAmountQuery;
import com.zeroone.star.project.query.j10.sale.SaleDayStatisticQuery;
import com.zeroone.star.project.query.j10.statistics.CustomerServiceDayStatisticQuery;
import com.zeroone.star.project.query.j10.statistics.ScheduleDayStatisticQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j10.customer.CustomerNewStatisticsVO;
import com.zeroone.star.project.vo.j10.customer.CustomerOrderStatisticsVO;
import com.zeroone.star.project.vo.j10.operation.CapitalFlowSummaryVO;
import com.zeroone.star.project.vo.j10.customer.*;
import com.zeroone.star.project.vo.j10.customer_service.CustomerWaybillCountVO;
import com.zeroone.star.project.vo.j10.customer_service.cost.CustomerServiceCostVO;
import com.zeroone.star.project.vo.j10.operation.OilCardRateVO;
import com.zeroone.star.project.vo.j10.operation.PayFlowVO;
import com.zeroone.star.project.vo.j10.operation.ReceiveFlowVO;
import com.zeroone.star.project.vo.j10.operation.VehicleWaybillStatisticsVO;
import com.zeroone.star.project.vo.j10.sale.SaleAmountStatisticVO;
import com.zeroone.star.project.vo.j10.sale.SaleDayStatisticVO;
import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticVO;
import com.zeroone.star.project.vo.j10.statistics.ScheduleDayStatisticVO;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.http.ResponseEntity;

/**
 * <p>
 * 描述：统计报表相关接口
 * </p>
 * <p>
 * 版权：&copy;01星球
 * </p>
 * <p>
 * 地址：01星球总部
 * </p>
 *
 * @author j10组
 * @version 1.0.0
 */
public interface StatisticsApis {

    /**
     * 分页查询待收款订单数据
     * @param query
     * @return
     */
    JsonVO<PageDTO<WaitReceiveOrderAmountVO>> queryWaitReceiveOrder(WaitReceiveOrderPageQuery query);

    /**
     * 导出待收款订单数据
     * @param query
     * @return
     */
    ResponseEntity<byte[]> exportWaitReceiveOrder(WaitReceiveOrderPageQuery query);

    /**
     * <p>
     * 描述：客户新增统计 接口
     * </p>
     *
     * @param query 统计年份和销售负责人等查询条件，企业ID由登录上下文获取
     * @return 客户每月新增数量统计
     * @author Jacobzp
     * @version 1.0.0
     */
    JsonVO<CustomerNewStatisticsVO> queryNewCustomers(CustomerNewQuery query);

    /**
     * <p>
     * 描述：客户运单月统计 接口
     * </p>
     *
     * @param query 客户名称、年份和分页等查询条件
     * @return 客户分页统计及筛选范围内全部客户的月合计
     * @author Jacobzp
     * @version 1.0.0
     */
    JsonVO<CustomerOrderStatisticsVO> queryWaybills(CustomerOrderQuery query);

    /**
     * <p>
     * 描述：客户订单月统计 接口
     * </p>
     *
     * @param query 客户名称、年份和分页等查询条件
     * @return 客户分页统计及筛选范围内全部客户的月合计
     * @author Jacobzp
     * @version 1.0.0
     */
    JsonVO<CustomerOrderStatisticsVO> queryOrders(CustomerOrderQuery query);

    /**
     * <p>
     * 描述：导出客户订单量或运单量月统计 接口
     * </p>
     *
     * @param query 客户名称、年份和统计类型等筛选条件，导出时不分页
     * @return Excel 文件字节响应
     * @author Jacobzp
     * @version 1.0.0
     */
    ResponseEntity<byte[]> exportCustomerOrders(CustomerOrderFilterQuery query);

    /**
     *
     * <p>
     * 查询运营日报
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 17:28:40
     */
    JsonVO<PageDTO<ScheduleDayStatisticVO>> queryScheduleDayStatisticList(ScheduleDayStatisticQuery query);

    /**
     *
     * <p>
     * 导出运营日报
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 17:45:18
     */
    ResponseEntity<byte[]> exportScheduleDayStatisticList(ScheduleDayStatisticQuery query);

    /**
     *
     * <p>
     * 查询运单利润
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 19:05:19
     */
    JsonVO<PageDTO<com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO>> queryWaybillProfitList(
            com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery query);

    /**
     *
     * <p>
     * 导出运单利润
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 19:09:19
     */
    ResponseEntity<byte[]> exportWaybillProfitList(com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery query);

    /**
     * 查询客服日报
     * @param query 查询条件
     * @return 客服日报列表
     */
    JsonVO<PageDTO<CustomerServiceDayStatisticVO>> queryCustomerServiceDayStatisticList(CustomerServiceDayStatisticQuery query);

    /**
     * 导出客服日报
     * @param query 查询条件
     * @return Excel 文件字节流，响应头携带文件名
     */
    ResponseEntity<byte[]> exportCustomerServiceDayStatisticList(CustomerServiceDayStatisticQuery query);

    /**
     * 查询外调车油卡比例
     *
     * @param query
     * @return
     */
    JsonVO<PageDTO<OilCardRateVO>> queryOilCardRate(OilCardRatePageQuery query);

    /**
     * 导出外调车油卡比例表
     *
     * @param query
     * @return
     */
    ResponseEntity<byte[]> exportOilCardRate(OilCardRatePageQuery query);

    /**
     * 统计车辆运单信息
     *
     * @param query
     * @return
     */
    JsonVO<PageDTO<VehicleWaybillStatisticsVO>> countVehicleWaybill(VehicleWaybillStatisticsPageQuery query);

    /**
     * 导出统计车辆运单信息
     *
     * @param query
     * @return
     */
    ResponseEntity<byte[]> exportVehicleWaybill(VehicleWaybillStatisticsPageQuery query);

    /**
     * 查询客服每日的运单数量
     * @param query
     * @return
     */
    JsonVO<PageDTO<CustomerWaybillCountVO>> queryCustomerWaybillCount(CustomerWaybillCountPageQuery query);

    /**
     * 导出客服每日的运单数量
     * @param query
     * @return
     */
    ResponseEntity<byte[]> exportCustomerWaybillCount(CustomerWaybillCountPageQuery query);

    /**
     * <p>
     * 查询客户毛利明细
     * </p>
     *
     * @param query 查询条件
     * @return 返回JSON形式的明细列表
     * @author Eye
     * version 1.0.0
     */
    public JsonVO<PageDTO<CustomerGrossProfitDetailsVO>> queryCustomerGrossProfitDetails(CustomerProfitQuery query);

    /**
     * <p>
     * 查询客户毛利的合计
     * </p>
     *
     * @param query 查询条件
     * @return 返回JSON形式的合计信息
     * @author Eye
     * version 1.0.0
     */
    public JsonVO<CustomerGrossProfitStatisticsVO> queryCustomerGrossProfitStatistics(CustomerProfitFilterQuery query);
    /**
     * <p>
     * 导出Excel表
     * </p>
     *
     * @param query 查询条件
     * @return 返回Excel表的下载地址
     * @author Eye
     * version 1.0.0
     */
    ResponseEntity<byte[]> exportCustomerGrossProfitStatistics(CustomerProfitFilterQuery query);
    
    /**
     *客服成本数据分页查询
     * @param query 查询条件（查询日期必填，员工ID可选）
     * @return
     */
    JsonVO<PageDTO<CustomerServiceCostVO>> queryCustomerServiceCost(customerServiceCostQuery query);

    /**
     * 客服成本Excel表导出
     *
     * @param query    查询条件（查询日期必填，员工ID可选）
     * @return
     */
    ResponseEntity<byte[]> exportCustomerServiceCostExcel(customerServiceCostQuery query);

    /**
     * 获取应收流水统计信息（条件+分页）。
     * @param query 日期范围和分页参数
     * @return 应收核销流水分页
     */
    JsonVO<PageDTO<ReceiveFlowVO>> queryReceiveFlow(CapitalFlowPageQuery query);

    /**
     * 获取应付流水统计信息（条件+分页）。
     * @param query 日期范围和分页参数
     * @return 应付流水分页
     */
    JsonVO<PageDTO<PayFlowVO>> queryPayFlow(CapitalFlowPageQuery query);

    /**
     * 获取资金流水汇总信息。
     * @param query 日期范围
     * @return 筛选范围内的应收、应付汇总金额
     */
    JsonVO<CapitalFlowSummaryVO> queryCapitalFlowSummary(CapitalFlowSummaryQuery query);

    /**
     * 分页查询销售日报表
     *
     * @param query 查询条件
     * @return 销售日报表分页数据
     */
    JsonVO<PageDTO<SaleDayStatisticVO>> querySaleDayStatisticList(SaleDayStatisticQuery query);

    /**
     * 导出销售日报表
     *
     * @param query    查询条件
     * @param response 响应对象
     */
    ResponseEntity<byte[]> exportSaleDayStatisticList(SaleDayStatisticQuery query, HttpServletResponse response);

    /**
     * 分页查询销售收入成本明细表
     *
     * @param query 查询条件
     * @return 销售收入成本明细表分页数据
     */
    JsonVO<PageDTO<SaleAmountStatisticVO>> querySaleAmountStatisticList(SaleAmountQuery query);

    /**
     * 导出销售收入成本明细表
     *
     * @param query    查询条件
     * @param response 响应对象
     */
    ResponseEntity<byte[]> exportSaleAmountStatisticList(SaleAmountQuery query, HttpServletResponse response);
    /**
     * 获取销售目标统计信息（条件+分页）。
     * @param query 年份、销售人员和分页条件
     * @return 员工销售目标分页数据
     */
    JsonVO<PageDTO<SalesTargetVO>> querySalesTarget(SalesTargetQuery query);

    /**
     * 获取销售应收统计信息（条件+分页）。
     * @param query 业务月份、销售人员和分页条件
     * @return 销售应收统计分页数据
     */
    JsonVO<PageDTO<SalesReceiveVO>> querySalesReceive(SalesReceiveQuery query);

    /**
     * 导出销售应收统计信息。
     * @param filter 业务筛选条件，不分页
     * @return Excel附件文件流
     */
    ResponseEntity<byte[]> exportSalesReceive(SalesReceiveFilterDTO filter);

    /**
     * 获取客户日报统计信息（条件+分页）
     * @param query 查询条件
     * @return 客户日报分页数据
     */
    JsonVO<PageDTO<CustomerDailyVO>> queryCustomerDailyList(CustomerDailyQuery query);

    /**
     * 导出客户日报
     * @param query 查询条件
     * @return Excel 下载标识
     */
    ResponseEntity<byte[]> exportCustomerDailyList(CustomerDailyQuery query);
}
