package com.zeroone.star.project.j3.businesstype;

import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeNameVO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeAddDTO;
import com.zeroone.star.project.dto.j3.businesstype.BusinessTypeDTO;
import com.zeroone.star.project.query.j3.businesstype.BusinessTypeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.businesstype.BusinessTypeVO;

import java.util.List;

/**
 * <p>
 * 描述：业务类型接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j3
 * @since 2026-11-17
 */
public interface BusinessTypeApis {

    /**
     * 获取业务类型名称列表
     *
     * @return 名称列表
     */
    JsonVO<List<BusinessTypeNameVO>> queryBusinessTypeNames();

    /**
     * 获取业务类型列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<BusinessTypeVO>> queryBusinessTypeList(@Valid @ParameterObject BusinessTypeQuery query);

    /**
     * 新增业务类型
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addBusinessType(@Valid BusinessTypeAddDTO dto);

    /**
     * 修改业务类型
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyBusinessType(@Valid BusinessTypeDTO dto);

    /**
     * 删除业务类型
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeBusinessType(List<Long> ids);
}
