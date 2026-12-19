package com.zeroone.star.j9.transport.contract.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.contract.ContractAddDTO;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import com.zeroone.star.project.vo.j9.contract.ContractVO;

/**
 * 合同服务：列表查询（合同管理1）与创建/撤销（合同管理2/5）并集。
 */
public interface ContractService extends IService<ContractDO> {

    /**
     * 分页查询当前企业的合同列表（含附件批量解析）。
     */
    PageDTO<ContractVO> queryContractList(ContractQuery query);

    /**
     * 按 ID 查询合同实体。
     */
    ContractDO getContractById(Long contractId);

    /**
     * 创建合同，返回合同 ID。
     */
    Long addContract(ContractAddDTO contractAddDTO);

    /**
     * 撤销（作废）合同：校验企业归属并置状态为已撤销。
     */
    void updateContractStatus(Long contractId, Long enterpriseId);
}
