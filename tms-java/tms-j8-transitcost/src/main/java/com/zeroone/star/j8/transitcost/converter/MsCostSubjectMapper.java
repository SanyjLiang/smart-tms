package com.zeroone.star.j8.transitcost.converter;

import com.zeroone.star.j8.transitcost.entity.CostSubjectDO;
import com.zeroone.star.project.dto.j8.transitcost.CostSubjectAddDTO;
import com.zeroone.star.project.vo.j8.transitcost.CostSubjectVO;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * 费用科目 MapStruct 转换器
 * 注意：不能放在 mapper 包下，否则会被 MyBatis 的 @MapperScan 扫描成 MyBatis mapper
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsCostSubjectMapper {

    /**
     * 费用科目DO对象转换为费用科目VO对象
     * @param costSubjectDO 费用科目DO对象
     * @return 费用科目VO对象
     */
    CostSubjectVO costSubjectDOToCostSubjectVO(CostSubjectDO costSubjectDO);

    /**
     * 费用科目AddDTO对象转换为费用科目DO对象
     * @param costSubjectAddDTO 费用科目AddDTO对象
     * @return 费用科目DO对象
     */
    CostSubjectDO costSubjectAddDTOToCostSubjectDO(CostSubjectAddDTO costSubjectAddDTO);
}
