package com.zeroone.star.sysmanager.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaAddDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaDTO;
import com.zeroone.star.project.query.j2.sm.ar.AreaQuery;
import com.zeroone.star.project.vo.j2.sm.ar.AreaNodeVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaVO;
import com.zeroone.star.sysmanager.entity.AreaDO;

import java.util.List;

/**
 * 地区管理业务接口。
 *
 * @author aliaosha
 * @version 1.0.0
 */
public interface IAreaService extends IService<AreaDO> {

    /**
     * 获取指定地区下的子级地区名称列表。
     */
    List<AreaNodeVO> queryAreaNameList(Long parentCode, String keyword);

    /**
     * 获取指定地区下的子级地区列表，支持条件查询和分页。
     */
    PageDTO<AreaVO> queryAreaList(AreaQuery query);

    /**
     * 新增地区。
     */
    Long addArea(AreaAddDTO dto);

    /**
     * 修改地区基本信息。
     */
    Long modifyArea(AreaDTO dto);

    /**
     * 删除地区。
     */
    Long deleteArea(Long areaCode);
}
