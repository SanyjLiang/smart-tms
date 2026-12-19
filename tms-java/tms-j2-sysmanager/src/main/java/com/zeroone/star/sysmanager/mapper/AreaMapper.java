package com.zeroone.star.sysmanager.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j2.sm.ar.AreaQuery;
import com.zeroone.star.project.vo.j2.sm.ar.AreaNodeVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaVO;
import com.zeroone.star.sysmanager.entity.AreaDO;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * 地区数据访问接口。
 *
 * @author aliaosha
 * @version 1.0.0
 */
public interface AreaMapper extends BaseMapper<AreaDO> {

    /**
     * 查询指定地区下的子级地区节点。
     *
     * @param parentCode 父级地区编码，0 表示顶级地区
     * @param keyword    地区名称、全称或编码搜索关键字，可以为空
     * @return 地区节点列表
     */
    List<AreaNodeVO> selectNodeList(
            @Param("parentCode") Long parentCode,
            @Param("keyword") String keyword
    );

    /**
     * 分页查询指定地区下的子级地区列表。
     *
     * @param page  分页参数
     * @param query 查询条件
     * @return 分页结果
     */
    IPage<AreaVO> selectAreaPage(
            Page<AreaVO> page,
            @Param("query") AreaQuery query
    );

    /**
     * 统计指定地区的直接下级地区数量。
     *
     * @param parentCode 父级地区编码
     * @return 下级地区数量
     */
    Long countByParentCode(@Param("parentCode") Long parentCode);
}
