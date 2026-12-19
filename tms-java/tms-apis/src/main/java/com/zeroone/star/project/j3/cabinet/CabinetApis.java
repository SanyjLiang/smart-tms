package com.zeroone.star.project.j3.cabinet;

import jakarta.validation.Valid;
import org.springdoc.core.annotations.ParameterObject;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.vo.j3.cabinet.CabinetNameVO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetAddDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetDTO;
import com.zeroone.star.project.query.j3.cabinet.CabinetQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j3.cabinet.CabinetVO;

import java.util.List;

/**
 * <p>
 * 描述：柜型接口定义
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j6
 * @since 2026-11-17
 */
public interface CabinetApis {

    /**
     * 获取柜型名称列表
     *
     * @return 名称列表
     */
    JsonVO<List<CabinetNameVO>> queryCabinetNames();

    /**
     * 获取柜型列表（条件+分页）
     *
     * @param query 查询条件
     * @return 分页列表
     */
    JsonVO<PageDTO<CabinetVO>> queryCabinetList(@Valid @ParameterObject CabinetQuery query);

    /**
     * 新增柜型
     *
     * @param dto 新增数据
     * @return 新增数据编号
     */
    JsonVO<Long> addCabinet(@Valid CabinetAddDTO dto);

    /**
     * 修改柜型
     *
     * @param dto 修改数据
     * @return 修改数据编号
     */
    JsonVO<Long> modifyCabinet(@Valid CabinetDTO dto);

    /**
     * 删除柜型
     *
     * @param ids 要删除数据的编号
     * @return 删除数据编号
     */
    JsonVO<List<Long>> removeCabinet(List<Long> ids);
}
