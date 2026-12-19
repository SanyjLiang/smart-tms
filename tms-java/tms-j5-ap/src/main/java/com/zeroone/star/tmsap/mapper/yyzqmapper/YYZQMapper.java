package com.zeroone.star.tmsap.mapper.yyzqmapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.j5.ap.GetApPageListVO;
import com.zeroone.star.tmsap.entity.TPayOrder;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

@Mapper
public interface YYZQMapper extends BaseMapper<TPayOrder> {
    Page<GetApPageListVO> getApPageList(@Param("page") Page<GetApPageListVO> page,
                                       @Param("query") GetApPageListQuery query);
}
