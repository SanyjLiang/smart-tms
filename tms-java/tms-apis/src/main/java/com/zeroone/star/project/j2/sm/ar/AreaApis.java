package com.zeroone.star.project.j2.sm.ar;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaAddDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaDTO;
import com.zeroone.star.project.query.j2.sm.ar.AreaQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaNodeVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaVO;

import java.util.List;

/**
 * 系统设置-地区管理接口。
 *
 * <p>
 * 提供地区树节点查询、地区分页列表、新增地区、修改地区和删除地区接口。
 * 地区最多支持 4 级：1省、2市、3县区、4街道乡镇。
 * </p>
 *
 * @author aliaosha
 * @version 1.0.0
 */
public interface AreaApis {

    /**
     * 获取指定地区下的子级地区名称列表。
     *
     * @param parentCode 父级地区编码，查询顶级地区时传 0
     * @param keyword    地区名称、地区全称或地区编码搜索关键字，可以为空
     * @return 子级地区节点列表
     */
    JsonVO<List<AreaNodeVO>> queryAreaNameList(Long parentCode, String keyword);

    /**
     * 获取指定地区下的子级地区列表，支持条件查询和分页。
     *
     * @param query 地区查询条件，包含父级编码、地区名称和分页参数
     * @return 子级地区分页数据
     */
    JsonVO<PageDTO<AreaVO>> queryAreaList(AreaQuery query);

    /**
     * 新增地区。
     *
     * <p>
     * parentCode 为 0 时表示新增顶级地区；
     * depth 由后端根据父级地区自动计算，最多支持 4 级。
     * </p>
     *
     * @param dto 新增地区数据
     * @return 新增地区的地区编码
     */
    JsonVO<Long> addArea(AreaAddDTO dto);

    /**
     * 修改地区基本信息。
     *
     * <p>
     * 修改时只允许修改地区名称和地区全称，地区编码作为主键不允许修改。
     * </p>
     *
     * @param dto 修改地区数据
     * @return 修改地区的地区编码
     */
    JsonVO<Long> modifyArea(AreaDTO dto);

    /**
     * 删除地区。
     *
     * <p>
     * 存在下级地区时不允许删除。
     * </p>
     *
     * @param areaCode 地区编码
     * @return 删除地区的地区编码
     */
    JsonVO<Long> deleteArea(Long areaCode);
}