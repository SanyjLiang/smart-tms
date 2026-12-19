package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j8.receivable.entity.TReceiveOrderWaybill;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 收款单-运单费用明细 Mapper 接口
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
public interface TReceiveOrderWaybillMapper extends BaseMapper<TReceiveOrderWaybill> {

    /**
     * 批量插入运单明细，一条 insert 写完整批，不在循环里逐条执行
     *
     * @param list 运单明细列表，不能为空
     * @return 插入行数
     */
    int insertBatch(@Param("list") List<TReceiveOrderWaybill> list);
}