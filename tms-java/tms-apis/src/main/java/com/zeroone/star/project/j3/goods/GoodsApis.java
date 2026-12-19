package com.zeroone.star.project.j3.goods;

import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsAddDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsDTO;
import com.zeroone.star.project.query.j3.goods.GoodsQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.goods.GoodsVO;

import java.util.List;

/**
 * <p>
 * 描述：货物管理接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
public interface GoodsApis {

    /**
     * 获取货物管理列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<GoodsVO>> queryGoodsList(@Valid @ParameterObject GoodsQuery query);

    /**
     * 新增货物管理
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addGoods(@Valid GoodsAddDTO dto);

    /**
     * 修改货物管理
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyGoods(@Valid GoodsDTO dto);

    /**
     * 删除货物管理
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeGoods(List<Long> ids);
}
