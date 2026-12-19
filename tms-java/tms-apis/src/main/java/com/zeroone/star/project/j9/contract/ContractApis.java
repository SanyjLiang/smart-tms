package com.zeroone.star.project.j9.contract;

import com.zeroone.star.project.dto.j9.contract.*;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j9.contract.ContractQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.contract.ContractVO;
import org.springframework.core.io.Resource;
import org.springframework.http.ResponseEntity;
/**
 * 合同管理接口定义。
 */
public interface ContractApis {
    /**
     * 创建合同
     * @param contractAddDTO
     * @return
     */
    JsonVO<Long> addContract(ContractAddDTO contractAddDTO);

    /**
     * 更新合同
     * @param dto
     * @return
     */
    JsonVO<Boolean> updateContract(ContractUpdateDTO dto);

    /**
     * 下载合同
     * @param contractId
     * @return
     */
    ResponseEntity<?> getContractFile( Long contractId);


    /**
     * 撤销合同
     * @param contractId
     * @return
     */
    JsonVO<Boolean> updateContractStatus( Long contractId);

    /**
     * 分页获取合同列表。
     * @param query 查询条件，包括关键字、合同状态、合同类型、创建日期范围和分页参数
     * @return 合同列表及分页信息
     */
    JsonVO<PageDTO<ContractVO>> queryContractList(ContractQuery query);
}