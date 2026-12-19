package com.zeroone.star.sysmanager.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseAddDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseUpdateDTO;
import com.zeroone.star.project.query.j2.sm.em.EnterpriseQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseDetailVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseListVO;
import com.zeroone.star.sysmanager.entity.EnterpriseDO;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Max;
import jakarta.validation.constraints.Min;
import jakarta.validation.constraints.NotNull;

public interface IEnterpriseService {

    /**
     * 获取企业列表（条件+分页）
     * @param query 企业查询条件，含分页参数
     * @return 企业分页数据
     */
    PageDTO<EnterpriseListVO> queryEnterprisePage(EnterpriseQuery query);

    /**
     * 获取企业详情
     * @param enterpriseId 企业id
     * @return 企业详情，不存在或已删除返回null
     */
    EnterpriseDetailVO queryEnterpriseDetail(Long enterpriseId);

    /**
     * 新增企业
     * @param addDTO 新增企业数据
     * @return 新增企业id
     */
    Long addEnterprise(EnterpriseAddDTO addDTO);

    /**
     * 修改企业
     * @param enterpriseId
     * @param updateDTO
     * @return
     */
    JsonVO<Boolean> update(Long enterpriseId, EnterpriseUpdateDTO updateDTO);

    /**
     * 删除企业
     * @param enterpriseId
     * @return
     */
    JsonVO<Boolean> remove(Long enterpriseId);


    /**
     * 启用或禁用企业
     * @param enterpriseId
     * @param disabledFlag
     * @param version
     * @return
     */
    JsonVO<Boolean> updateStatus(Long enterpriseId, @NotNull(message = "企业禁用状态不能为空") @Min(value = 0, message = "企业禁用状态只能为0或1") @Max(value = 1, message = "企业禁用状态只能为0或1") Integer disabledFlag, @Min(value = 0, message = "版本号不能小于0") Long version);
}
