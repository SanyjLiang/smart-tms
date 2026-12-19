package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeAddDTO;
import com.zeroone.star.project.dto.j3.contracttype.ContractTypeDTO;
import com.zeroone.star.project.entity.ContractTypeDO;
import com.zeroone.star.project.query.j3.contracttype.ContractTypeQuery;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeNameVO;
import com.zeroone.star.project.vo.j3.contracttype.ContractTypeVO;

import java.util.List;

/**
 * 业务资料-合同类型服务接口
 *
 * @author j3
 * @since 2026-11-24
 */
public interface IContractTypeService extends IService<ContractTypeDO> {

    /**
     * 获取合同类型名称列表
     *
     * @return 合同类型名称列表
     */
    List<ContractTypeNameVO> listContractTypeNames();

    /**
     * 条件分页查询合同类型
     *
     * @param query 查询条件
     * @return 分页查询结果
     */
    IPage<ContractTypeVO> listContractTypes(ContractTypeQuery query);

    /**
     * 新增合同类型
     *
     * @param dto 新增合同类型参数
     * @return 新增合同类型ID
     */
    Long saveContractType(ContractTypeAddDTO dto);

    /**
     * 修改合同类型
     *
     * @param dto 修改合同类型参数
     * @return 合同类型ID
     */
    Long updateContractType(ContractTypeDTO dto);

    /**
     * 批量删除合同类型
     *
     * @param ids 合同类型ID列表
     * @return 已删除的合同类型ID列表
     */
    List<Long> removeContractType(List<Long> ids);
}
