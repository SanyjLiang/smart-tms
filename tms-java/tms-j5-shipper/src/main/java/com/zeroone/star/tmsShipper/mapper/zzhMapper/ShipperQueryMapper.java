package com.zeroone.star.tmsShipper.mapper.zzhMapper;

import com.zeroone.star.project.dto.j5.shipper.zzh.EmployeeNameDTO;
import com.zeroone.star.project.dto.j5.shipper.zzh.ShipperLatestTrackDTO;
import com.zeroone.star.project.dto.j5.shipper.zzh.ShipperOrderCountDTO;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.Collection;
import java.util.List;

public interface ShipperQueryMapper {

    @Select("""
            <script>
            SELECT shipper_id AS shipperId, COUNT(*) AS orderCount
            FROM t_order
            WHERE deleted_flag = 0
              AND enterprise_id = #{enterpriseId}
              AND shipper_id IN
            <foreach collection="shipperIds" item="shipperId" open="(" separator="," close=")">
                #{shipperId}
            </foreach>
            GROUP BY shipper_id
            </script>
            """)
    List<ShipperOrderCountDTO> countOrdersByShipperIds(@Param("enterpriseId") Long enterpriseId,
                                                       @Param("shipperIds") Collection<Long> shipperIds);

    @Select("""
            <script>
            SELECT shipper_id AS shipperId, track_content AS trackContent, track_time AS trackTime
            FROM (
                SELECT shipper_id,
                       track_content,
                       track_time,
                       ROW_NUMBER() OVER (
                           PARTITION BY shipper_id
                           ORDER BY track_time DESC, track_id DESC
                       ) AS rowNum
                FROM t_shipper_track
                WHERE shipper_id IN
                <foreach collection="shipperIds" item="shipperId" open="(" separator="," close=")">
                    #{shipperId}
                </foreach>
            ) track
            WHERE rowNum = 1
            </script>
            """)
    List<ShipperLatestTrackDTO> findLatestTracksByShipperIds(@Param("shipperIds") Collection<Long> shipperIds);

    @Select("""
            <script>
            SELECT employee_id AS employeeId, actual_name AS actualName
            FROM t_employee
            WHERE deleted_flag = 0
              AND employee_id IN
            <foreach collection="employeeIds" item="employeeId" open="(" separator="," close=")">
                #{employeeId}
            </foreach>
            </script>
            """)
    List<EmployeeNameDTO> findEmployeeNamesByIds(@Param("employeeIds") Collection<Long> employeeIds);
}
