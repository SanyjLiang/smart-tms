package com.zeroone.star.j9.transport.route;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j9.transport.route.entity.TransportRouteDO;
import com.zeroone.star.j9.transport.route.entity.TransportRoutePathDO;
import com.zeroone.star.project.query.j9.route.RoutePageQuery;
import com.zeroone.star.project.vo.j9.route.RouteListVO;
import com.zeroone.star.project.vo.j9.route.RouteNameVO;
import org.apache.ibatis.annotations.Delete;
import org.apache.ibatis.annotations.Insert;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

import java.util.List;

@Mapper
public interface RouteMapper extends BaseMapper<TransportRouteDO> {

    IPage<RouteListVO> selectRoutePage(Page<RouteListVO> page,
                                       @Param("q") RoutePageQuery query,
                                       @Param("enterpriseId") Long enterpriseId);


    @Select("""
        SELECT transport_route_id AS id, transport_route_name AS routeName
        FROM t_transport_route
        WHERE enterprise_id = #{enterpriseId} AND deleted_flag = 0
          AND transport_route_type = #{routeType} AND disabled_flag = 0
        ORDER BY transport_route_id
        """)
    List<RouteNameVO> selectRouteNameList(@Param("routeType") Long routeType,
                                          @Param("enterpriseId") Long enterpriseId);


    TransportRouteDO selectRouteDetail(@Param("routeId") Long routeId, @Param("enterpriseId") Long enterpriseId);

    @Select("""
            SELECT transport_route_id
            FROM t_transport_route
            WHERE transport_route_id = #{routeId} AND enterprise_id = #{enterpriseId} AND deleted_flag = 0
            FOR UPDATE
            """)
    Long selectRouteIdForUpdate(@Param("routeId") Long routeId, @Param("enterpriseId") Long enterpriseId);

    @Update("""
            <script>
            UPDATE t_transport_route
            SET transport_route_name = #{transportRouteName}, transport_route_type = #{transportRouteType},
                mileage = #{mileage}, update_time = CURRENT_TIMESTAMP
                <if test="disabledFlag != null">, disabled_flag = #{disabledFlag}</if>
            WHERE transport_route_id = #{transportRouteId} AND enterprise_id = #{enterpriseId} AND deleted_flag = 0
            </script>
            """)
    int updateRoute(TransportRouteDO route);

    @Delete("DELETE FROM t_transport_route_path WHERE transport_route_id = #{routeId}")
    int deletePathsByRouteId(@Param("routeId") Long routeId);

    @Insert("""
            <script>
            INSERT INTO t_transport_route_path (
                transport_route_path_id, transport_route_id, type, province, province_name, city, city_name,
                district, district_name, address, contact_name, contact_phone
            ) VALUES
            <foreach collection="paths" item="path" separator=",">
                (#{path.transportRoutePathId}, #{path.transportRouteId}, #{path.type},
                 #{path.province}, #{path.provinceName}, #{path.city}, #{path.cityName},
                 #{path.district,jdbcType=VARCHAR}, #{path.districtName,jdbcType=VARCHAR},
                 #{path.address,jdbcType=VARCHAR}, #{path.contactName,jdbcType=VARCHAR},
                 #{path.contactPhone,jdbcType=VARCHAR})
            </foreach>
            </script>
            """)
    int insertPaths(@Param("paths") List<TransportRoutePathDO> paths);
}
