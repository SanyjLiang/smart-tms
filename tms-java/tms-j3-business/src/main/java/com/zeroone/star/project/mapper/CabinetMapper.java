package com.zeroone.star.project.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.project.entity.CabinetDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

/**
 * <p>
 * 描述：Cabinet 数据库操作接口
 * </p>
 * @author 祝鸣泽
 */
@Mapper
public interface CabinetMapper extends BaseMapper<CabinetDO> {

    /**
     * 统计被订单引用的柜型数量（只算未删除的订单）
     *
     * @param ids 柜型编号
     * @return 被引用的柜型数量
     */
    @Select("""
            <script>
            SELECT COUNT(DISTINCT cabinet_id)
            FROM t_order
            WHERE deleted_flag = 0
              AND cabinet_id IN
            <foreach collection="ids" item="id" open="(" separator="," close=")">#{id}</foreach>
            </script>
            """)
    long countOrderRefs(@Param("ids") List<Long> ids);
}