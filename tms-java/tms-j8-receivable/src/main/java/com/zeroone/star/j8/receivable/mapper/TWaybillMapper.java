package com.zeroone.star.j8.receivable.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j8.receivable.entity.TWaybill;
import com.zeroone.star.j8.receivable.excel.SubmitSettlementExcelRow;
import com.zeroone.star.project.query.j8.receivable.SubmitSettlementQuery;
import org.apache.ibatis.annotations.Param;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 运单 Mapper 接口
 * </p>
 *
 * @author Featherwit022
 * @since 2026-11-23
 */
public interface TWaybillMapper extends BaseMapper<TWaybill> {

    /**
     * 按主键批量加载运单，只取提交核算要用的列。
     * 用 FOR UPDATE 锁行，避免两批同时提交同一批运单时重复生成收款单明细
     *
     * @param waybillIds 运单ID集合，不能为空
     * @return 运单列表
     */
    List<TWaybill> selectSubmitList(@Param("waybillIds") List<Long> waybillIds);

    /**
     * 批量回写运单的提交核算标记，只更新仍是未提交状态的运单；
     * 同时把运单业务日期改写为本次弹窗选择的业务日期（businessDate 为 null 时不改写）
     *
     * @param waybillIds        运单ID集合
     * @param submitReceiveFlag 目标标记值
     * @param businessDate      本次提交选择的业务日期，可为 null
     * @return 实际更新行数
     */
    int updateSubmitReceiveFlag(@Param("waybillIds") List<Long> waybillIds,
                                @Param("submitReceiveFlag") Integer submitReceiveFlag,
                                @Param("businessDate") LocalDateTime businessDate);

    /**
     * 按条件查询导出数据，不分页，只取导出需要的列
     *
     * @param query 查询条件
     * @return 导出数据行
     */
    List<SubmitSettlementExcelRow> selectExportList(@Param("query") SubmitSettlementQuery query);
}