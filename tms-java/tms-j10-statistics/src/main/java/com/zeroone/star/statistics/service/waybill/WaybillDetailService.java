package com.zeroone.star.statistics.service.waybill;

import com.zeroone.star.project.dto.j10.statistics.WaybillReportDTO;
import com.zeroone.star.project.dto.j10.statistics.WaybillCostDTO;
import com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO;
import com.zeroone.star.project.vo.j10.statistics.WaybillProfitCostVO;
import com.zeroone.star.project.vo.j10.statistics.WaybillProfitReceiveCostVO;
import com.zeroone.star.statistics.mapper.WaybillProfitMapper;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;

/**
 * 运单利润明细装配：按运单 ID 批量回填关联资料、税额与应收/应付费用，避免 N+1 查库。
 *
 * @author RecursiveEcho
 */
@Service
public class WaybillDetailService {
    private final WaybillProfitMapper mapper;

    public WaybillDetailService(WaybillProfitMapper mapper) {
        this.mapper = mapper;
    }

    /**
     * 为运单基础列表批量装配关联资料、税额及应收/应付费用明细。
     */
    public List<WaybillProfitVO> getWaybillCostByVoList(List<WaybillReportDTO> waybillVOList, long enterpriseId) {
        if (waybillVOList.isEmpty()) {
            return new ArrayList<>();
        }
        List<Long> waybillIdList = waybillVOList.stream().map(WaybillReportDTO::getWaybillId).toList();
        // 1. 回填货主、车队、司机、车辆、合同等关联信息并计算税额
        buildDriverVehicleFleetOrder(waybillVOList, enterpriseId, waybillIdList);
        // 2. 批量查出所有运单的应收、应付费用明细，按 waybillId 分组方便内存匹配
        Map<Long, List<WaybillCostDTO>> receiveCostMap = mapper.selectReceiveCosts(enterpriseId, waybillIdList)
                .stream().collect(Collectors.groupingBy(WaybillCostDTO::getWaybillId));
        Map<Long, List<WaybillCostDTO>> payCostMap = mapper.selectPayCosts(enterpriseId, waybillIdList)
                .stream().collect(Collectors.groupingBy(WaybillCostDTO::getWaybillId));
        // 3. 把 DTO 拷贝为前端展示用的 WaybillProfitVO，并挂上各自的应收/应付费用列表
        List<WaybillProfitVO> result = new ArrayList<>();
        for (WaybillReportDTO waybill : waybillVOList) {
            WaybillProfitVO detail = new WaybillProfitVO();
            BeanUtils.copyProperties(waybill, detail);
            detail.setCostList(payCostMap.getOrDefault(waybill.getWaybillId(), List.of()).stream().map(cost -> {
                WaybillProfitCostVO vo = new WaybillProfitCostVO();
                BeanUtils.copyProperties(cost, vo);
                return vo;
            }).toList());
            detail.setReceiveCostList(receiveCostMap.getOrDefault(waybill.getWaybillId(), List.of()).stream().map(cost -> {
                WaybillProfitReceiveCostVO vo = new WaybillProfitReceiveCostVO();
                BeanUtils.copyProperties(cost, vo);
                return vo;
            }).toList());
            result.add(detail);
        }
        return result;
    }

    /**
     * 批量回填运单关联资料（货主/公司/柜型/司机/车辆/调度/业务员/合同号）并计算税额。
     */
    private void buildDriverVehicleFleetOrder(List<WaybillReportDTO> waybillVOList, long enterpriseId,
                                             List<Long> waybillIdList) {
        Map<Long, WaybillProfitVO> relatedInfoMap = mapper.selectRelatedInfo(enterpriseId, waybillIdList)
                .stream().collect(Collectors.toMap(WaybillProfitVO::getWaybillId, e -> e));
        // 原版每张运单对应一份有效合同；不再把不同合同号拼成字符串。
        Map<Long, WaybillProfitVO> contractMap = mapper.selectContracts(enterpriseId, waybillIdList)
                .stream().collect(Collectors.toMap(WaybillProfitVO::getWaybillId, e -> e));
        for (WaybillReportDTO waybill : waybillVOList) {
            WaybillProfitVO related = relatedInfoMap.get(waybill.getWaybillId());
            waybill.setShortName(related.getShortName());
            waybill.setEnterpriseName(related.getEnterpriseName());
            waybill.setContainerBusinessTypeName(related.getContainerBusinessTypeName());
            waybill.setCabinetName(related.getCabinetName());
            waybill.setDriverName(related.getDriverName());
            waybill.setVehicleNumber(related.getVehicleNumber());
            waybill.setScheduleName(related.getScheduleName());
            waybill.setShipperManagerName(related.getShipperManagerName());
            // 税额公式：税额 = 含税应收金额 / (100 + 税点) * 税点（即先倒算出不含税基数，再乘税点，保留 2 位小数）
            BigDecimal taxAmount = waybill.getReceiveAmount().divide(
                    BigDecimal.valueOf(100).add(waybill.getTaxPoint()), 10, RoundingMode.HALF_UP);
            waybill.setTaxAmount(taxAmount.multiply(waybill.getTaxPoint()).setScale(2, RoundingMode.HALF_UP));
            WaybillProfitVO contract = contractMap.get(waybill.getWaybillId());
            if (contract != null) {
                waybill.setContractCode(contract.getContractCode());
            }
        }
    }
}
