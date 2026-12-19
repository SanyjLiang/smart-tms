package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.project.entity.BusinessTypeDo;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface BusinessTypeMapper extends BaseMapper<BusinessTypeDo> {

    /**
     * 统计被订单引用的业务类型数量（只算未删除的订单）
     */
    @Select("""
            <script>
            SELECT COUNT(DISTINCT container_business_type_id)
            FROM t_order
            WHERE deleted_flag = 0
              AND container_business_type_id IN
            <foreach collection="ids" item="id" open="(" separator="," close=")">#{id}</foreach>
            </script>
            """)
    long countOrderRefs(@Param("ids") List<Long> ids);
}
