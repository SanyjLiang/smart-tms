package com.zeroone.star.project.j3.company;

import jakarta.validation.Valid;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.company.CompanyAddDTO;
import com.zeroone.star.project.dto.j3.company.CompanyDTO;
import com.zeroone.star.project.query.j3.company.CompanyQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.company.CompanyVO;

import java.util.List;

/**
 * <p>
 * 描述：船公司接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 离
 * @since 2026-11-20
 */
public interface CompanyApis {

    /**
     * 获取船公司列表（条件+分页）
     *
     * @param query 查询条件（关键字、创建时间范围、状态、页码与条数）
     * @return 分页后的船公司列表
     */
    JsonVO<PageDTO<CompanyVO>> queryCompanyList(@Valid CompanyQuery query);

    /**
     * 新增船公司
     *
     * @param dto 新增数据（公司名称、公司编号必填）
     * @return 新增的船公司ID
     */
    JsonVO<Long> addCompany(@Valid CompanyAddDTO dto);

    /**
     * 修改船公司
     *
     * @param dto 修改数据（companyId 必填）
     * @return 修改的船公司ID
     */
    JsonVO<Long> modifyCompany(@Valid CompanyDTO dto);

    /**
     * 删除船公司
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeCompany(List<Long> ids);
}
