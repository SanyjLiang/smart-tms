package com.zeroone.star.project.j9.waybill;

import com.zeroone.star.project.dto.j9.waybill.WaybillCostDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillCashSettleDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillOilCardSettleDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeDetailVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeStatisticsVO;

public interface WaybillFeeApis {

    /**
     * 获取运单费用详细
     * 返回费用弹窗所需的运单基础信息、应付明细和应收明细。
     *
     * @param waybillId 运单ID
     * @return 运单费用详情
     */
    JsonVO<WaybillFeeDetailVO> queryWaybillFeeDetail(Long waybillId);

    /**
     * 获取符合列表筛选条件的运单费用汇总
     * @param query
     * @return
     * */
    JsonVO<WaybillFeeStatisticsVO> countWaybillFeeStatistics(WaybillPageQuery query);

    /**
     * 修改费用。
     * 接收运单的应收、应付费用明细。
     *
     * @param dto 修改费用数据，包含运单ID及应收、应付费用项
     * @return 操作结果提示
     */
    JsonVO<String> modifyCost(WaybillCostDTO dto);

    /**
     * 提交应付结算（现金费用结算）。
     * 发起现金结算申请，不执行实际付款。
     *
     * @param dto 现金结算申请参数
     * @return 操作结果提示
     */
    JsonVO<String> addCashSettlement(WaybillCashSettleDTO dto);

    /**
     * 油卡充值申请。
     * 发起油卡结算申请，不执行实际充值。
     *
     * @param dto 油卡结算申请参数
     * @return 操作结果提示
     */
    JsonVO<String> addOilCardSettlement(WaybillOilCardSettleDTO dto);

}
