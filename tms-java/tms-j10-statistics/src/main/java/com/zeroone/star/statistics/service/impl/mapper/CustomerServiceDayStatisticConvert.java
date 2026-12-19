package com.zeroone.star.statistics.service.impl.mapper;

import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticExportVO;
import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticVO;
import com.zeroone.star.statistics.result.EmployeeResult;
import com.zeroone.star.statistics.result.OrderStatisticResult;
import com.zeroone.star.statistics.result.PayOrderStatisticResult;
import com.zeroone.star.statistics.result.WaybillStatisticResult;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.factory.Mappers;

import java.math.BigDecimal;
import java.util.List;

/**
 * <p>描述：客服日报 - Result 转 VO 的类型转换（MapStruct，放 service 实现包下，各人自己定义）</p>
 *
 * @author xiaoyang
 * @version 1.0.0
 */
@Mapper
public interface CustomerServiceDayStatisticConvert {

    CustomerServiceDayStatisticConvert INSTANCE = Mappers.getMapper(CustomerServiceDayStatisticConvert.class);

    /**
     * 员工基础信息 → VO（员工ID/姓名/部门）
     */
    @Mapping(source = "actualName", target = "employeeName")
    CustomerServiceDayStatisticVO toVO(EmployeeResult employee);

    /**
     * 订单统计 → VO（订单量、异常订单量）
     */
    @Mapping(target = "orderCount", ignore = true)
    void updateOrder(OrderStatisticResult order, @org.mapstruct.MappingTarget CustomerServiceDayStatisticVO vo);

    /**
     * 运单统计 → VO（运单量、应收、应付、公司）
     */
    @Mapping(source = "receiveAmount", target = "totalReceiveAmount")
    @Mapping(source = "payableAmount", target = "totalPayableAmount")
    @Mapping(source = "enterpriseNames", target = "enterpriseName")
    @Mapping(target = "payableAmount", ignore = true)
    void updateWaybill(WaybillStatisticResult waybill, @org.mapstruct.MappingTarget CustomerServiceDayStatisticVO vo);

    /**
     * 付款单统计 → VO（应付单量、应付金额）
     */
    @Mapping(source = "payableAmount", target = "payableAmount")
    void updatePayOrder(PayOrderStatisticResult payOrder, @org.mapstruct.MappingTarget CustomerServiceDayStatisticVO vo);

    /**
     * 列表转换
     */
    List<CustomerServiceDayStatisticVO> toVOList(List<EmployeeResult> employees);

    /**
     * VO → 导出VO（同名自动映射；比例转为“xx%”文本）
     */
    @Mapping(target = "serialNo", ignore = true)
    @Mapping(target = "rateText", expression = "java(toRateText(vo.getRate()))")
    CustomerServiceDayStatisticExportVO toExportVO(CustomerServiceDayStatisticVO vo);

    List<CustomerServiceDayStatisticExportVO> toExportVOList(List<CustomerServiceDayStatisticVO> vos);

    /** 比例转百分比文本 */
    default String toRateText(BigDecimal rate) {
        return rate == null ? "" : rate.stripTrailingZeros().toPlainString() + "%";
    }
}
