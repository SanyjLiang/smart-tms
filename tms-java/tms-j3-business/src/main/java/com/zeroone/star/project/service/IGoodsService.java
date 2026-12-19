package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsAddDTO;
import com.zeroone.star.project.dto.j3.goods.GoodsDTO;
import com.zeroone.star.project.entity.GoodsDO;
import com.zeroone.star.project.query.j3.goods.GoodsQuery;
import com.zeroone.star.project.vo.j3.goods.GoodsVO;

import java.util.List;

/**
 * <p>
 * 描述：货物管理 服务类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j3
 * @since 2026-11-25
 */
public interface IGoodsService extends IService<GoodsDO> {

    /**
     * 分页查询货物列表
     *
     * @param query 查询条件
     * @return 分页结果
     */
    PageDTO<GoodsVO> queryGoodsList(GoodsQuery query);

    /**
     * 新增货物
     *
     * @param dto 新增数据
     * @return 新增货物编号，失败返回 null
     */
    Long addGoods(GoodsAddDTO dto);

    /**
     * 修改货物
     *
     * @param dto 修改数据，必须包含货物编号
     * @return 修改后的货物编号
     */
    Long modifyGoods(GoodsDTO dto);

    /**
     * 批量删除货物（逻辑删除，deleted_flag 置为 1）
     *
     * @param ids 要删除的货物编号集合
     * @return 实际删除成功的货物编号
     */
    List<Long> removeGoods(List<Long> ids);
}
