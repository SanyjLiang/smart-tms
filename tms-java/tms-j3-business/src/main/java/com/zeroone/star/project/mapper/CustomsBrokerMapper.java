package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.entity.CustomsBrokerDo;
import com.zeroone.star.project.query.j3.customsbroker.CustomsBrokerQuery;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

/**
 * 报关行Mapper
 * author: 祝鸣泽
 */
@Mapper
public interface CustomsBrokerMapper extends BaseMapper<CustomsBrokerDo> {

    /**
     * 按条件分页查询报关行
     */
    IPage<CustomsBrokerDo> selectPageByCondition(Page<CustomsBrokerDo> page,
                                                 @Param("query") CustomsBrokerQuery query);

    /**
     * 统计指定编号且未删除的报关行数量（新增时编号查重）
     */
    Long selectCountByCode(@Param("customsBrokerCode") String customsBrokerCode);

    /**
     * 统计指定编号且排除自身后的未删除报关行数量（修改时编号查重）
     */
    Long selectCountByCodeExcludeId(@Param("customsBrokerCode") String customsBrokerCode,
                                    @Param("excludeId") Long excludeId);
}
