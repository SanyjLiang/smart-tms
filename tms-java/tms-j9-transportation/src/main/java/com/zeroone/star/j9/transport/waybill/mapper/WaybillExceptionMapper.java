package com.zeroone.star.j9.transport.waybill.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j9.transport.waybill.entity.WaybillExceptionDO;
import com.zeroone.star.project.vo.j9.waybill.WaybillExceptionVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

@Mapper
public interface WaybillExceptionMapper extends BaseMapper<WaybillExceptionDO> {
    @Select("""
        SELECT e.exception_id, e.waybill_id, e.exception_type,
               CASE e.exception_type
                   WHEN 10 THEN '装货地点位置异常'
                   WHEN 20 THEN '卸货地点位置异常'
                   ELSE '未知异常'
               END AS exception_type_name,
               e.exception_message, e.create_user_name, e.create_time
        FROM t_waybill_exception e
        INNER JOIN t_waybill w ON w.waybill_id = e.waybill_id
        WHERE e.waybill_id = #{waybillId} AND e.deleted_flag = 0
          AND w.enterprise_id = #{enterpriseId}
        ORDER BY e.create_time DESC, e.exception_id DESC
        """)
    List<WaybillExceptionVO> selectExceptionList(@Param("waybillId") Long waybillId,
                                               @Param("enterpriseId") Long enterpriseId);

    @Select("""
        SELECT COUNT(1) FROM t_waybill
        WHERE waybill_id = #{waybillId} AND enterprise_id = #{enterpriseId}
        """)
    long countAccessibleWaybill(@Param("waybillId") Long waybillId,
                               @Param("enterpriseId") Long enterpriseId);
}
