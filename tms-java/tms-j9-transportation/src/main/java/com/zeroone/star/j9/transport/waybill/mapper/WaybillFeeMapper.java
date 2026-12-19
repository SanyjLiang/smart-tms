package com.zeroone.star.j9.transport.waybill.mapper;

import com.zeroone.star.j9.transport.waybill.entity.PayOrderCostDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderReceiveDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillCostDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillReceiveCostDO;
import org.apache.ibatis.annotations.Mapper;
import lombok.Data;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeStatisticsVO;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import org.apache.ibatis.annotations.Param;

import java.util.List;
import java.util.Map;
import java.time.LocalDate;
import java.math.BigDecimal;
import java.time.LocalDateTime;

/** 运单费用维护与现金、油卡结算申请的数据操作。 */
@Mapper
public interface WaybillFeeMapper {

    /** 先锁规则再锁流水；规则锁也覆盖当天尚无流水的首次申请。 */
    Map<String, Object> selectPayNumberRuleForUpdate(@Param("businessName") String businessName);

    List<Map<String, Object>> selectPayNumberRecordsForUpdate(@Param("serialNumberId") Long serialNumberId,
                                                             @Param("recordDate") LocalDate recordDate);

    int insertPayNumberRecord(@Param("serialNumberId") Long serialNumberId,
                              @Param("recordDate") LocalDate recordDate,
                              @Param("lastNumber") Long lastNumber, @Param("now") LocalDateTime now);

    int updatePayNumberRecord(@Param("serialNumberId") Long serialNumberId,
                              @Param("recordDate") LocalDate recordDate,
                              @Param("lastNumber") Long lastNumber, @Param("now") LocalDateTime now);

    int updatePayNumberRule(@Param("serialNumberId") Long serialNumberId,
                            @Param("lastNumber") Long lastNumber, @Param("now") LocalDateTime now);

    int countPayOrderNumber(@Param("number") String number);

    List<WaybillCostDO> selectPayableCosts(@Param("waybillId") Long waybillId,
                                         @Param("enterpriseId") Long enterpriseId);

    List<WaybillReceiveCostDO> selectReceiveCosts(@Param("waybillId") Long waybillId,
                                                @Param("enterpriseId") Long enterpriseId);

    /** 当前读须在Service事务内调用。 */
    List<WaybillCostDO> selectPayableCostsForUpdate(@Param("waybillId") Long waybillId,
                                                  @Param("enterpriseId") Long enterpriseId);

    List<WaybillReceiveCostDO> selectReceiveCostsForUpdate(@Param("waybillId") Long waybillId,
                                                         @Param("enterpriseId") Long enterpriseId);

    /** 只更新指定运单的金额、备注；空集合不更新，重复ID由Service拒绝。 */
    int updatePayableCosts(@Param("waybillId") Long waybillId,
                           @Param("enterpriseId") Long enterpriseId,
                           @Param("items") List<WaybillCostDO> items);

    int updateReceiveCosts(@Param("waybillId") Long waybillId,
                           @Param("enterpriseId") Long enterpriseId,
                           @Param("items") List<WaybillReceiveCostDO> items);

    /** 读取并锁定非作废申请，包含未支付和支付失败状态。 */
    List<PayOrderDO> selectActivePayOrdersForUpdate(@Param("waybillId") Long waybillId,
                                                  @Param("enterpriseId") Long enterpriseId);

    /** 读取本运单结算对象的有效银行卡快照，无匹配返回null。 */
    PayOrderReceiveDO selectDriverBank(@Param("waybillId") Long waybillId,
                                       @Param("enterpriseId") Long enterpriseId,
                                       @Param("bankId") Long bankId);

    PayOrderReceiveDO selectFleetBank(@Param("waybillId") Long waybillId,
                                      @Param("enterpriseId") Long enterpriseId,
                                      @Param("bankId") Long bankId);

    /** 读取并锁定本企业未删除、未禁用的副卡ID。 */
    Long selectUsableOilCardForUpdate(@Param("oilCardId") Long oilCardId,
                                      @Param("enterpriseId") Long enterpriseId);

    /** 主键由上层生成，归属信息取自运单。 */
    int insertPayOrder(@Param("order") PayOrderDO order,
                       @Param("enterpriseId") Long enterpriseId);

    /** 批量复制真实费用快照；上层按批次检查行数，全部批次共用申请事务。 */
    int insertPayOrderCosts(@Param("payOrderId") Long payOrderId,
                            @Param("items") List<PayOrderCostDO> items,
                            @Param("enterpriseId") Long enterpriseId);

    /** 收款快照仅可写入当前企业现金申请。 */
    int insertPayOrderReceive(@Param("receive") PayOrderReceiveDO receive,
                              @Param("enterpriseId") Long enterpriseId);

    int updateFlowInstanceId(@Param("payOrderId") Long payOrderId,
                             @Param("enterpriseId") Long enterpriseId,
                             @Param("flowInstanceId") Long flowInstanceId);

    /* ===== 费用详情/统计查询（运单管理3-4，爱睡觉）===== */

    /**
     * 读取应付费用明细，包含已付金额和零金额费用项。
     *
     * @param waybillId 运单主键
     * @return 应付费用明细。查无记录时返回空列表
     */
    List<WaybillCostDO> selectPayableCostsByWaybillId(@Param("waybillId") Long waybillId,
                                                    @Param("enterpriseId") Long enterpriseId);

    /**
     * 读取应收费用明细，保留零金额费用项。
     *
     * @param waybillId 运单主键
     * @return 应收费用明细。查无记录时返回空列表
     */
    List<WaybillReceiveCostDO> selectReceiveCostsByWaybillId(@Param("waybillId") Long waybillId,
                                                           @Param("enterpriseId") Long enterpriseId);

    /**
     * 复用列表筛选条件，在数据库汇总全部匹配运单的五项金额。
     *
     * @param query 统计筛选条件，分页参数对汇总无影响
     * @return 单行聚合结果，无匹配记录时各项为零
     */
    FeeStatisticsResult countWaybillFeeStatistics(@Param("query") WaybillPageQuery query,
                                                 @Param("enterpriseId") Long enterpriseId);

    /**
     * 接收费用汇总 SQL 的单行结果，由业务层转换为接口返回对象。
     */
    @Data
    class FeeStatisticsResult {
        /** 应收总额。 */
        private BigDecimal receiveAmount;
        /** 司机工资合计。 */
        private BigDecimal salaryAmount;
        /** 在途费用合计。 */
        private BigDecimal carCostAmount;
        /** 应付总额。 */
        private BigDecimal payableAmount;
        /** 利润合计。 */
        private BigDecimal profitAmount;
    }
}
