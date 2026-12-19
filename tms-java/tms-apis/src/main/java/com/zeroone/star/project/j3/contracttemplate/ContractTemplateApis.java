package com.zeroone.star.project.j3.contracttemplate;

import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateNameVO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateAddDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateDTO;
import com.zeroone.star.project.query.j3.contracttemplate.ContractTemplateQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateVO;

import java.util.List;

/**
 * <p>
 * 描述：合同模板接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
public interface ContractTemplateApis {

    /**
     * 获取合同模板名称列表
     *
     * @return 名称列表
     */
    JsonVO<List<ContractTemplateNameVO>> queryContractTemplateNames();

    /**
     * 获取合同模板列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<ContractTemplateVO>> queryContractTemplateList(@Valid @ParameterObject ContractTemplateQuery query);

    /**
     * 获取合同模板详情
     *
     * @param id 编号
     * @return 详情
     */
    JsonVO<ContractTemplateDTO> queryContractTemplateDetail(Long id);

    /**
     * 新增合同模板
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addContractTemplate(@Valid ContractTemplateAddDTO dto);

    /**
     * 修改合同模板
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyContractTemplate(@Valid ContractTemplateDTO dto);

    /**
     * 删除合同模板
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeContractTemplate(List<Long> ids);
}
