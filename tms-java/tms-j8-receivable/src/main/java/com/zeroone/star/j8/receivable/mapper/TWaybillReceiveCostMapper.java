package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j8.receivable.entity.TWaybillReceiveCost;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 运单应收费用 Mapper 接口
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
public interface TWaybillReceiveCostMapper extends BaseMapper<TWaybillReceiveCost> {

    /**
     * 按运单ID批量汇总应收费用，一次查询拿到整批金额，避开循环查单
     *
     * @param waybillIds 运单ID集合，不能为空
     * @return 每个运单一行，costAmount 为该运单应收费用合计
     */
    List<TWaybillReceiveCost> selectCostSumByWaybillIds(@Param("waybillIds") List<Long> waybillIds);
}