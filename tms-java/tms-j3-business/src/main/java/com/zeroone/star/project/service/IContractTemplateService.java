package com.zeroone.star.project.service;

import com.zeroone.star.project.entity.ContractTemplateDO;
import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateAddDTO;
import com.zeroone.star.project.dto.j3.contracttemplate.ContractTemplateDTO;
import com.zeroone.star.project.query.j3.contracttemplate.ContractTemplateQuery;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateNameVO;
import com.zeroone.star.project.vo.j3.contracttemplate.ContractTemplateVO;

import java.util.List;

/**
 * <p>
 * 合同模板 服务类
 * </p>
 *
 * @author 奈奈
 * @since 2026-11-21
 */
public interface IContractTemplateService extends IService<ContractTemplateDO> {

    /**
     * 获取启用状态的合同模板名称列表
     */
    List<ContractTemplateNameVO> listTemplateNames();

    /**
     * 按条件分页查询合同模板列表
     */
    PageDTO<ContractTemplateVO> pageTemplates(ContractTemplateQuery query);

    /**
     * 查询合同模板详情
     *
     * @param id 模板编号
     * @return 模板详情，模板不存在时返回 null
     */
    ContractTemplateDTO getTemplateDetail(Long id);

    /**
     * 新增合同模板
     *
     * @param dto 新增数据
     * @return 新增数据编号，插入失败时返回 null
     */
    Long addTemplate(ContractTemplateAddDTO dto);

    /**
     * 修改合同模板
     *
     * @param dto 修改数据
     * @return 是否修改成功
     */
    boolean modifyTemplate(ContractTemplateDTO dto);

    /**
     * 批量删除合同模板
     *
     * @param ids 合同模板编号集合
     * @return 删除成功的编号列表
     */
    List<Long> removeTemplates(List<Long> ids);
}
