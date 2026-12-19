package com.zeroone.star.project.j3.contracttype;

import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeNameVO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeVO;

import java.util.List;

/**
 * <p>
 * 描述：合同类型接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-17
 */
public interface ContractTypeApis {

    /**
     * 获取合同类型名称列表
     *
     * @return 名称列表
     */
    JsonVO<List<ContractTypeNameVO>> queryContractTypeNames();

    /**
     * 获取合同类型列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<ContractTypeVO>> queryContractTypeList(@Valid @ParameterObject ContractTypeQuery query);

    /**
     * 新增合同类型
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addContractType(@Valid ContractTypeAddDTO dto);

    /**
     * 修改合同类型
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyContractType(@Valid ContractTypeDTO dto);

    /**
     * 删除合同类型
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeContractType(List<Long> ids);
}
