package com.zeroone.star.tmsap.mapper.strawmapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.project.query.j5.ap.straw.OrderQuery;
import com.zeroone.star.tmsap.entity.TPayOrder;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

@Mapper
public interface ExportOrderMapper extends BaseMapper<TPayOrder> {
    List<TPayOrder> exportQuery(@Param("q") OrderQuery query, @Param("userId") Long userId);
}
