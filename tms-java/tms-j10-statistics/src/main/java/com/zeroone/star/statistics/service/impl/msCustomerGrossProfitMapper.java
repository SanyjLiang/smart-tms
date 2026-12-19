package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.dto.j10.customer.CustomerGrossProfitDetailsDTO;
import com.zeroone.star.project.vo.j10.customer.CustomerGrossProfitDetailsVO;
import com.zeroone.star.statistics.entity.CustomerGrossProfitDetailsDO;
import org.mapstruct.InheritInverseConfiguration;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.ReportingPolicy;

import java.util.List;

/**
 * <p>
 * 描述：客户毛利 DO / DTO / VO 转换
 * </p>
 *
 * @author j10组-Eye
 * @version 1.0.2
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.WARN)
public interface msCustomerGrossProfitMapper {

    @Mapping(target = "selfVehicleReceivables", source = "ownedReceived")
    @Mapping(target = "affiliatedVehicleReceivables", source = "affiliatedReceived")
    @Mapping(target = "outsourcedVehicleReceivables", source = "dispatchedReceived")
    @Mapping(target = "totalReceivables", source = "totalReceived")
    @Mapping(target = "uninvoicedAmount", source = "unbilledInvoices")
    @Mapping(target = "invoicedAmount", source = "totalInvoices")
    @Mapping(target = "selfVehicleWaybillCount", source = "ownedVehicles")
    @Mapping(target = "affiliatedVehicleWaybillCount", source = "affiliatedVehicles")
    @Mapping(target = "outsourcedVehicleWaybillCount", source = "dispatchedVehicles")
    @Mapping(target = "totalWaybills", source = "waybillCount")
    @Mapping(target = "selfVehiclePayables", source = "ownedAmount")
    @Mapping(target = "affiliatedVehiclePayables", source = "affiliatedAmount")
    @Mapping(target = "outsourcedVehiclePayables", source = "dispatchedAmount")
    @Mapping(target = "totalPayables", source = "totalPayed")
    @Mapping(target = "wages", source = "driverWages")
    @Mapping(target = "taxes", source = "taxAmount")
    @Mapping(target = "grossProfit", source = "totalProfit")
    @Mapping(target = "grossProfitMargin", source = "profitPoint")
    @Mapping(target = "salesperson", source = "managerName")
    @Mapping(target = "customerName", source = "shipperName")
    CustomerGrossProfitDetailsDTO toDTO(CustomerGrossProfitDetailsDO source);

    /**
     * DTO -> DO（导出、缓存回写时可能用到）
     */
    @InheritInverseConfiguration(name = "toDTO")
    @Mapping(target = "enterpriseId", ignore = true)
    CustomerGrossProfitDetailsDO toDO(CustomerGrossProfitDetailsDTO source);

    /**
     * DTO -> VO（字段同名，直接映射；VO 不含 shipperId）
     */
    CustomerGrossProfitDetailsVO toVO(CustomerGrossProfitDetailsDTO source);

    List<CustomerGrossProfitDetailsDTO> toDTOList(List<CustomerGrossProfitDetailsDO> source);

    List<CustomerGrossProfitDetailsVO> toVOList(List<CustomerGrossProfitDetailsDTO> source);
}
