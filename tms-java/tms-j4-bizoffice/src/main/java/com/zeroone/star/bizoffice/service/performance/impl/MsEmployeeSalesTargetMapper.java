package com.zeroone.star.bizoffice.service.performance.impl;

import com.zeroone.star.bizoffice.entity.performance.EmployeeSalesTargetDO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.performance.EmployeeSalesTargetModifyDTO;
import com.zeroone.star.project.vo.j4.bizoffice.performance.EmployeeSalesTargetVO;
import org.mapstruct.Mapper;
import org.mapstruct.ReportingPolicy;

/**
 * <p>
 * 描述：员工业绩目标对象转换（MapStruct）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 友人帐
 * @version 1.0.0
 */
@Mapper(componentModel = "spring", unmappedTargetPolicy = ReportingPolicy.IGNORE)
public interface MsEmployeeSalesTargetMapper {

    /**
     * 新增入参转换为实体
     * @param dto 新增业绩目标入参
     * @return 业绩目标实体
     */
    EmployeeSalesTargetDO addDtoToDo(EmployeeSalesTargetAddDTO dto);

    /**
     * 修改入参转换为实体
     * @param dto 修改业绩目标入参
     * @return 业绩目标实体
     */
    EmployeeSalesTargetDO modifyDtoToDo(EmployeeSalesTargetModifyDTO dto);

    /**
     * 实体转换为出参
     * @param entity 业绩目标实体
     * @return 业绩目标出参
     */
    EmployeeSalesTargetVO doToVo(EmployeeSalesTargetDO entity);
}
