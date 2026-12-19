package com.zeroone.star.statistics.mapper;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j10.customer.CustomerDailyQuery;
import com.zeroone.star.project.query.j10.customer.WaitReceiveOrderPageQuery;
import com.zeroone.star.project.query.j10.customer_service.CustomerWaybillCountPageQuery;
import com.zeroone.star.project.query.j10.operation.OilCardRatePageQuery;
import com.zeroone.star.project.query.j10.operation.VehicleWaybillStatisticsPageQuery;
import com.zeroone.star.project.vo.j10.customer.CustomerDailyVO;
import com.zeroone.star.project.vo.j10.operation.VehicleWaybillStatisticsVO;
import com.zeroone.star.statistics.result.*;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.Collection;
import java.util.List;
import java.util.Set;

/**
 * 多个统计接口mapper
 */
@Mapper
public interface MultiStatisticsMapper {


    /**
     * 查询运单信息
     * @param page
     * @param query
     * @return
     */
    List<OilCardRateResult> queryWaybillInfo(Page page, @Param("query") OilCardRatePageQuery query);

    /**
     * 查询油卡充值信息
     * @param auditStatusList
     * @return
     */
    List<OilCardRateResult> queryOilCardRechargeAmount(@Param("employeeIds") Set<Long> employeeIds,
                                                       @Param("auditStatusList") List<Integer> auditStatusList,
                                                       @Param("query") OilCardRatePageQuery query);

    /**
     * 查询车辆运单数量信息
     * @param page
     * @param query
     * @return
     */
    List<VehicleWaybillStatisticsVO> queryVehicleWaybillCount(Page page,
                                                             @Param("query") VehicleWaybillStatisticsPageQuery query);

    /**
     * 查询待收款订单信息
     * @param query
     * @return
     */
    List<WaitReceiveOrderResult> queryWaitReceiveOrderInfo(Page page,
                                                           @Param("query") WaitReceiveOrderPageQuery query);

    /**
     * 统计核销金额根据receiverOrderIds
     * @param receiveOrderIds
     */
    List<VerificationAmountResult> selectVerificationAmountByReceiveOrderIds(@Param("receiveOrderIds") Set<Long> receiveOrderIds,
                                                                             @Param("query") WaitReceiveOrderPageQuery query);

    /**
     * 查询员工信息通过shipperIds
     * @param receiveOrderIds
     * @param shipperIds
     * @param query
     * @return
     */
    List<WaitReceiveOrderResult> selectByReceiveOrderIds(@Param("receiveOrderIds") Set<Long> receiveOrderIds,
                                                         @Param("shipperIds") Set<Long> shipperIds,
                                                         @Param("query") WaitReceiveOrderPageQuery query);

    /**
     * 查询运单数量
     * @param page
     * @param query
     * @return
     */
    List<CustomerWaybillCountResult> queryWaybillCount(Page page,
                                                       @Param("query") CustomerWaybillCountPageQuery query);

    /**
     * 查询每天的运单数量
     * @param employeeIds
     * @param query
     * @return
     */
    List<CustomerWaybillCountResult> queryWaybillCountByDay(@Param("employeeIds") Set<Long> employeeIds,
                                                            @Param("query") CustomerWaybillCountPageQuery query);

    /**
     * 查询客户运单信息
     * @param page
     * @param query
     * @return
     */
    List<CustomerDailyVO> queryShipperWaybillInfo(Page page, CustomerDailyQuery query);

    /**
     * 查询已取消订单数量
     * @param query
     * @param shipperIds
     * @return
     */
    List<CustomerDailyVO> queryCancelOrderCount(@Param("query") CustomerDailyQuery query,
                                                @Param("shipperIds") Set<Long> shipperIds);

    /**
     * 查询运单号
     * @param query
     * @param shipperIds
     * @return
     */
    List<CustomerDailyResult> queryWaybillIds(@Param("query") CustomerDailyQuery query,
                                              @Param("shipperIds")Set<Long> shipperIds);

    /**
     * 查询去年运单数和金额
     * @param query
     * @param shipperIds
     * @return
     */
    List<CustomerDailyVO> queryLastYearWaybillInfo(@Param("query") CustomerDailyQuery query,
                                                   @Param("shipperIds")Set<Long> shipperIds);

    /**
     * 查询开票金额
     * @param waybillIds
     * @param makeInvoiceFlag
     * @param invoiceStatus
     * @param excludeCheckStatus
     * @return
     */
    List<CustomerDailyVO> queryInvoiceInfo(@Param("waybillIds") Set<Long> waybillIds,
                                           @Param("makeInvoiceFlag") Boolean makeInvoiceFlag,
                                           @Param("invoiceStatus") Integer invoiceStatus,
                                           @Param("excludeCheckStatus") Integer excludeCheckStatus);

    /**
     * 查询未开票但已核算的金额
     * @param waybillIds
     * @param makeInvoiceFlag
     * @param checkStatus
     * @return
     */
    List<CustomerDailyVO> queryNonInvoiceInfo(@Param("waybillIds") Set<Long> waybillIds,
                                              @Param("makeInvoiceFlag") Boolean makeInvoiceFlag,
                                              @Param("checkStatus") Integer checkStatus);

    /**
     * 查询逾期账单信息
     * @param query
     * @return
     */
    List<CustomerDailyResult> queryOverdueOrderInfo(@Param("query") CustomerDailyQuery query,
                                                    @Param("shipperIds") Set<Long> shipperIds);

    /**
     * 查询收款单信息
     * @param overdueReceiveOrderIds
     * @return
     */
    List<CustomerDailyResult> queryReceiveOrderInfo(Set<Long> overdueReceiveOrderIds);

    /**
     * 查询应收账款金额
     * @param waybillIds
     * @param excludeCheckStatus
     * @param excludeInvoiceStatus
     * @return
     */
    List<CustomerDailyResult> queryReceiveCostAmount(@Param("waybillIds") Set<Long> waybillIds,
                                                     @Param("excludeCheckStatus") Integer excludeCheckStatus,
                                                     @Param("excludeInvoiceStatus") Integer excludeInvoiceStatus);
}
