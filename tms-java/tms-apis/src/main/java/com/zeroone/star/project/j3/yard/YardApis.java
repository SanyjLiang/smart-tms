package com.zeroone.star.project.j3.yard;

import jakarta.validation.Valid;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.yard.YardNameVO;
import com.zeroone.star.project.dto.j3.yard.YardAddDTO;
import com.zeroone.star.project.dto.j3.yard.YardDTO;
import com.zeroone.star.project.query.j3.yard.YardQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.yard.YardVO;

import java.util.List;

/**
 * <p>
 * 描述：堆场接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
public interface YardApis {

    /**
     * 获取堆场名称列表
     *
     * @return 名称列表
     */
    JsonVO<List<YardNameVO>> queryYardNames();

    /**
     * 获取堆场列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<YardVO>> queryYardList(@Valid YardQuery query);

    /**
     * 新增堆场
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addYard(@Valid YardAddDTO dto);

    /**
     * 修改堆场
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyYard(@Valid YardDTO dto);

    /**
     * 删除堆场
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeYard(List<Long> ids);
}
