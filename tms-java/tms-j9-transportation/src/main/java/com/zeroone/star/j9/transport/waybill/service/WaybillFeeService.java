package com.zeroone.star.j9.transport.waybill.service;

import com.zeroone.star.project.dto.j9.waybill.WaybillCashSettleDTO;
import com.zeroone.star.project.dto.j9.waybill.WaybillCostDTO;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeStatisticsVO;
import com.zeroone.star.project.vo.j9.waybill.WaybillFeeDetailVO;
import com.zeroone.star.project.dto.j9.waybill.WaybillOilCardSettleDTO;

public interface WaybillFeeService {

    void modifyCost(WaybillCostDTO dto);

    void addCashSettlement(WaybillCashSettleDTO dto);

    void addOilCardSettlement(WaybillOilCardSettleDTO dto);

    /* ===== 费用详情/统计（运单管理3-4，爱睡觉）===== */

    /**
     * 统计当前企业内符合列表筛选条件的全部运单费用。
     *
     * @param query 与列表共用的筛选条件，分页参数对统计范围无影响
     * @return 五项金额合计，无匹配运单时各项为零
     */
    WaybillFeeStatisticsVO countWaybillFeeStatistics(WaybillPageQuery query);

    /**
     * 按运单 ID 查询费用页基础信息及应收、应付明细。
     *
     * @param waybillId 运单主键
     * @return 当前企业内的运单费用详情
     * @throws com.zeroone.star.project.exception.BusinessException 登录企业无效、运单不存在或无权访问
     */
    WaybillFeeDetailVO getWaybillFeeDetail(Long waybillId);
}
