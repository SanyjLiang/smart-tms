package com.zeroone.star.j8.transitcost.service.impl;

import com.zeroone.star.j8.transitcost.bo.SalaryBO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryAddDTO;
import com.zeroone.star.project.dto.j8.transitcost.SalaryDTO;
import com.zeroone.star.project.vo.j8.transitcost.SalaryVO;
import org.mapstruct.Mapper;
import org.mapstruct.Mapping;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 自有车-基本信息 对象转换器
 * </p>
 *
 * @author 七洛1037
 * @since 2026-11-23
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsSalaryMapper {

    /**
     * SalaryAddDTO对象转换为SalaryBO对象
     * @param dto SalaryAddDTO对象
     * @return SalaryBO对象
     */
    SalaryBO salaryAddDtoToSalaryBO(SalaryAddDTO dto);

    /**
     * SalaryDTO对象转换为SalaryBO对象
     * @param dto SalaryDTO对象
     * @return SalaryBO对象
     */
    SalaryBO salaryDtoToSalaryBO(SalaryDTO dto);

    /**
     * SalaryBO对象转换为SalaryVO对象
     * @param bo SalaryBO对象
     * @return SalaryVO对象
     */
    @Mapping(source = "waybillNumber", target = "waybillId")
    @Mapping(target = "confirmFlag", expression = "java(bo.getConfirmFlag() != null && bo.getConfirmFlag() == 1 ? \"已确认\" : \"未确认\")")
    SalaryVO salaryBoToSalaryVO(SalaryBO bo);
}
