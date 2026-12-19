package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.company.CompanyAddDTO;
import com.zeroone.star.project.dto.j3.company.CompanyDTO;
import com.zeroone.star.project.entity.CompanyDO;
import com.zeroone.star.project.query.j3.company.CompanyQuery;
import com.zeroone.star.project.vo.j3.company.CompanyVO;

import java.util.List;

/**
 * <p>
 * 描述：船公司 服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author 离
 * @since 2026-11-23
 */
public interface ICompanyService extends IService<CompanyDO> {

    /**
     * 获取船公司列表（条件 + 分页）
     *
     * @param query 查询条件
     * @return 分页结果
     */
    PageDTO<CompanyVO> listCompany(CompanyQuery query);

    /**
     * 新增船公司
     *
     * @param dto 新增数据
     * @return 新增的船公司ID
     */
    Long addCompany(CompanyAddDTO dto);

    /**
     * 修改船公司
     *
     * @param dto 修改数据（companyId 必填）
     * @return 修改的船公司ID
     */
    Long modifyCompany(CompanyDTO dto);

    /**
     * 批量删除船公司（逻辑删除）
     *
     * @param ids 要删除的船公司编号集合
     * @return 删除成功的编号列表
     */
    List<Long> removeCompany(List<Long> ids);
}
