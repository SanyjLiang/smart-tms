package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetAddDTO;
import com.zeroone.star.project.dto.j3.cabinet.CabinetDTO;
import com.zeroone.star.project.entity.CabinetDO;
import com.zeroone.star.project.query.j3.cabinet.CabinetQuery;
import com.zeroone.star.project.vo.j3.cabinet.CabinetNameVO;
import com.zeroone.star.project.vo.j3.cabinet.CabinetVO;

import java.util.List;

public interface CabinetService extends IService<CabinetDO> {
    List<CabinetNameVO> queryCabinetList();

    /**
     * 条件分页查询柜型列表
     *
     * @param query 查询条件
     * @return 分页结果
     */
    PageDTO<CabinetVO> pageList(CabinetQuery query);

    /**
     * 新增柜型
     *
     * @param dto 新增参数
     * @return 新增柜型编号
     */
    Long addCabinet(CabinetAddDTO dto);

    /**
     * 修改柜型
     *
     * @param dto 修改参数
     * @return 修改柜型编号
     */
    Long modifyCabinet(CabinetDTO dto);

    /**
     * 批量删除柜型（逻辑删除）
     *
     * @param ids 要删除的柜型编号
     * @return 实际删除的柜型编号
     */
    List<Long> removeCabinets(List<Long> ids);
}
