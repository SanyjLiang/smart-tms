package com.zeroone.star.project.j2.sm.em;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseAddDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseStatusDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseUpdateDTO;
import com.zeroone.star.project.query.j2.sm.em.EnterpriseQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseDetailVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseListVO;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Positive;


/**
 * 系统设置-企业管理接口，提供企业的分页查询、详情、新增、修改、删除与启禁用
 */
public interface EmApis {

    /**
     * 获取企业列表（条件加分页）
     * @param query 企业查询条件，包含分页参数
     * @return  企业分页数据，列表只返回名称、信用代码、联系人、所在地、类型和状态等关键列
     */
    JsonVO<PageDTO<EnterpriseListVO>> queryEnterprisePage(EnterpriseQuery query);

    /**
     * 获取企业详情
     * @param enterpriseId enterpriseId 企业ID
     * @return 企业详情数据，含创建人、创建时间、更新时间和版本号
     */
    JsonVO<EnterpriseDetailVO> queryEnterpriseDetail(@Positive(message = "企业id必须大于0") Long enterpriseId);

    /**
     * 新增企业
     * @param addDTO addDTO 新增企业数据
     * @return 新增企业的企业id
     */
    JsonVO<Long> addEnterprise(@Valid EnterpriseAddDTO addDTO);

    /**
     * 修改企业。
     *
     * @param enterpriseId 企业ID
     * @param updateDTO 需要修改的企业字段
     * @return 操作结果
     */
    JsonVO<Boolean> modifyEnterprise(
            @Positive(message = "企业ID必须大于0") Long enterpriseId,
            @Valid EnterpriseUpdateDTO updateDTO
    );

    /**
     * 删除单个企业，业务实现时采用软删除。
     *
     * @param enterpriseId 企业ID
     * @return 操作结果
     */
    JsonVO<Boolean> removeEnterprise(@Positive(message = "企业ID必须大于0") Long enterpriseId);

    /**
     * 启用或禁用企业。
     *
     * @param enterpriseId 企业ID
     * @param statusDTO 目标状态：0启用，1禁用
     * @return 操作结果
     */
    JsonVO<Boolean> modifyEnterpriseStatus(
            @Positive(message = "企业ID必须大于0") Long enterpriseId,
            @Valid EnterpriseStatusDTO statusDTO
    );

}