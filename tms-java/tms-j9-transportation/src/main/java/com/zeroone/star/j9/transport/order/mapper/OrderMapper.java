package com.zeroone.star.j9.transport.order.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j9.transport.order.entity.OrderGoodsDO;
import com.zeroone.star.j9.transport.order.entity.OrderPathDO;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import java.math.BigDecimal;
import com.zeroone.star.j9.transport.order.model.OrderDataTracer;
import com.zeroone.star.j9.transport.order.model.OrderEmployeeRef;
import com.zeroone.star.j9.transport.order.model.OrderSerialRecordRef;
import com.zeroone.star.j9.transport.order.model.OrderSerialRule;
import com.zeroone.star.j9.transport.order.model.OrderShipperRef;
import com.zeroone.star.j9.transport.order.model.OrderWaybillRef;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.Collection;
import java.util.List;
import com.zeroone.star.project.vo.j9.order.OrderDetailVO;
import com.zeroone.star.project.vo.j9.order.OrderListVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Delete;
import org.apache.ibatis.annotations.Insert;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Select;
import org.apache.ibatis.annotations.Update;

/**
 * <p>描述：订单模块数据访问接口</p>
 * <p>版权：&copy;01星球</p>
 *
 * <p>三个接口（批量改货主、导出、导入）用到的 SQL 集中在本接口与
 * {@code resources/mapper/order/OrderMapper.xml} 中，不拆跨模块 Mapper，
 * 避免与货主、员工、运单模块的同名数据访问重复。</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Mapper
public interface OrderMapper extends BaseMapper<OrderDO> {
    /** 一次查询请求中的有效货物类型，避免逐条货物访问字典。 */
    java.util.List<String> selectValidGoodsTypes(@Param("codes") java.util.List<String> codes);

    /**
     * 按主键批量查询未删除订单并加行锁，用于改货主时防止并发覆盖。
     *
     * @param orderIds     订单ID集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空
     * @return 命中的订单
     */
    List<OrderDO> selectByIdsForUpdate(@Param("orderIds") Collection<Long> orderIds,
                                       @Param("enterpriseId") Long enterpriseId);

    /**
     * 按导出条件查询订单，不分页。
     *
     * @param query        导出筛选条件
     * @param enterpriseId 当前登录企业ID，不能为空
     * @return 命中的订单
     */
    List<OrderDO> selectExportList(@Param("query") OrderPageQuery query,
                                   @Param("enterpriseId") Long enterpriseId);

    /**
     * 查询已存在的订单编号，用于导入查重。
     *
     * @param orderNos     订单编号集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空
     * @return 已存在的订单编号
     */
    List<String> selectExistingOrderNos(@Param("orderNos") Collection<String> orderNos,
                                        @Param("enterpriseId") Long enterpriseId);

    /**
     * 批量更新订单货主，并同步企业ID。
     *
     * @param orderIds          订单ID集合
     * @param shipperId         新货主ID
     * @param targetEnterpriseId 新货主所属企业ID
     * @param currentEnterpriseId 当前登录企业ID，作为更新条件
     * @param shipperContact    客户联系人，为空时不覆盖
     * @param remark            备注，为空时不覆盖
     * @param updateUserId      更新人ID
     * @return 实际更新条数
     */
    int updateShipperBatch(@Param("orderIds") Collection<Long> orderIds,
                           @Param("shipperId") Long shipperId,
                           @Param("targetEnterpriseId") Long targetEnterpriseId,
                           @Param("currentEnterpriseId") Long currentEnterpriseId,
                           @Param("shipperContact") String shipperContact,
                           @Param("remark") String remark,
                           @Param("updateUserId") Long updateUserId);

    /**
     * 按货主ID批量查询货主校验字段。
     *
     * @param shipperIds   货主ID集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空
     * @return 货主只读字段
     */
    List<OrderShipperRef> selectShippersByIds(@Param("shipperIds") Collection<Long> shipperIds,
                                              @Param("enterpriseId") Long enterpriseId);

    /**
     * 按货主名称批量查询货主，导入时用于名称匹配。
     *
     * @param names        货主名称集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空（必须按企业隔离）
     * @return 货主只读字段
     */
    List<OrderShipperRef> selectShippersByNames(@Param("names") Collection<String> names,
                                                @Param("enterpriseId") Long enterpriseId);

    /**
     * 按姓名批量查询员工，导入时用于调度员、创建人匹配。
     *
     * @param names        员工姓名集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空（必须按企业隔离）
     * @return 员工只读字段
     */
    List<OrderEmployeeRef> selectEmployeesByNames(@Param("names") Collection<String> names,
                                                  @Param("enterpriseId") Long enterpriseId);

    /**
     * 按员工ID批量查询员工，导出时用于展示调度员姓名。
     *
     * @param employeeIds  员工ID集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空
     * @return 员工只读字段
     */
    List<OrderEmployeeRef> selectEmployeesByIds(@Param("employeeIds") Collection<Long> employeeIds,
                                                @Param("enterpriseId") Long enterpriseId);

    /**
     * 查询订单下未作废的运单，用于改货主前校验。
     *
     * @param orderIds     订单ID集合，不能为空
     * @param enterpriseId 当前登录企业ID，不能为空
     * @return 运单只读字段
     */
    List<OrderWaybillRef> selectActiveWaybillsByOrderIds(@Param("orderIds") Collection<Long> orderIds,
                                                         @Param("enterpriseId") Long enterpriseId);

    /**
     * 统计运单已生成的收款单数量。
     *
     * @param waybillIds 运单ID集合，不能为空
     * @return 收款单明细数量
     */
    int countReceiveByWaybillIds(@Param("waybillIds") Collection<Long> waybillIds);

    /**
     * 级联更新未作废运单的货主与企业。
     *
     * @param orderIds            订单ID集合，不能为空
     * @param shipperId           新货主ID
     * @param targetEnterpriseId  新货主企业ID
     * @param currentEnterpriseId 当前登录企业ID，作为更新条件
     * @return 实际更新条数
     */
    int updateWaybillShipperByOrderIds(@Param("orderIds") Collection<Long> orderIds,
                                       @Param("shipperId") Long shipperId,
                                       @Param("targetEnterpriseId") Long targetEnterpriseId,
                                       @Param("currentEnterpriseId") Long currentEnterpriseId);

    /**
     * 按业务名称查询单号规则。
     *
     * @param businessName 业务名称
     * @return 单号规则，未配置时返回 null
     */
    OrderSerialRule selectSerialRuleByBusinessName(@Param("businessName") String businessName);

    /**
     * 查询当天流水并加行锁。
     *
     * @param serialNumberId 规则ID
     * @param recordDate     记录日期
     * @return 当天流水，不存在时返回 null
     */
    OrderSerialRecordRef selectSerialRecordForUpdate(@Param("serialNumberId") Long serialNumberId,
                                                     @Param("recordDate") LocalDate recordDate);

    /**
     * 新增当天流水。
     *
     * @param record 流水
     * @return 影响行数
     */
    int insertSerialRecord(OrderSerialRecordRef record);

    /**
     * 更新当天流水。
     *
     * @param serialNumberId 规则ID
     * @param recordDate     记录日期
     * @param lastNumber     最后流水号
     * @param lastTime       最后更新时间
     * @return 影响行数
     */
    int updateSerialRecordLastNumber(@Param("serialNumberId") Long serialNumberId,
                                     @Param("recordDate") LocalDate recordDate,
                                     @Param("lastNumber") Long lastNumber,
                                     @Param("lastTime") LocalDateTime lastTime);

    /**
     * 更新单号规则的最后值和最后时间。
     *
     * @param serialNumberId 规则ID
     * @param lastNumber     最后流水号
     * @param lastTime       最后更新时间
     * @return 影响行数
     */
    int updateSerialRuleLastNumber(@Param("serialNumberId") Long serialNumberId,
                                   @Param("lastNumber") Long lastNumber,
                                   @Param("lastTime") LocalDateTime lastTime);

    /**
     * 写一条单据操作记录。
     *
     * @param tracer 操作记录
     * @return 影响行数
     */
    int insertDataTracer(OrderDataTracer tracer);


    Page<OrderListVO> selectOrderPage(Page<OrderListVO> page, @Param("q") OrderPageQuery query,
                                      @Param("enterpriseId") Long enterpriseId);

    OrderDetailVO selectOrderDetail(@Param("orderId") Long orderId, @Param("enterpriseId") Long enterpriseId);

    /** 货主所属企业或授权关联企业均可使用该货主。 */
    @Select("""
            SELECT s.shipper_id, s.manager_id FROM t_shipper s
            WHERE s.shipper_id=#{shipperId} AND s.deleted_flag=0 AND s.disable_flag=0
              AND (s.enterprise_id=#{enterpriseId} OR EXISTS
                  (SELECT 1 FROM t_shipper_enterprise se
                   WHERE se.shipper_id=s.shipper_id AND se.enterprise_id=#{enterpriseId}))
            """)
    java.util.Map<String, Object> selectShipper(@Param("shipperId") Long shipperId,
                                                @Param("enterpriseId") Long enterpriseId);

    @Select("""
            SELECT COUNT(1) FROM t_employee e WHERE e.employee_id=#{id}
            AND e.deleted_flag=0 AND e.disabled_flag=0 AND e.leave_flag=0
            AND (e.enterprise_id=#{enterpriseId} OR EXISTS
              (SELECT 1 FROM t_oa_enterprise_employee ee
               WHERE ee.employee_id=CAST(e.employee_id AS CHAR) AND ee.enterprise_id=CAST(#{enterpriseId} AS CHAR)))
            """)
    int countEmployee(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);

    @Select("SELECT COUNT(1) FROM t_transport_route WHERE transport_route_id=#{id} AND enterprise_id=#{enterpriseId} AND deleted_flag=0 AND disabled_flag=0")
    int countRoute(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);

    @Select("SELECT COUNT(1) FROM t_material_business_type WHERE business_type_id=#{id} AND (enterprise_id=#{enterpriseId} OR enterprise_id IS NULL) AND deleted_flag=0 AND disabled_flag=0")
    int countBusinessType(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);

    @Select("SELECT COUNT(1) FROM t_material_cabinet WHERE cabinet_id=#{id} AND (enterprise_id=#{enterpriseId} OR enterprise_id IS NULL) AND deleted_flag=0 AND disabled_flag=0")
    int countCabinet(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);

    @Select("SELECT COUNT(1) FROM t_oa_enterprise WHERE enterprise_id=#{id} AND type=2 AND deleted_flag=0 AND disabled_flag=0")
    int countNetworkEnterprise(@Param("id") Long id);

    // ================= 取消 / 修改 / 分配司机 使用的 SQL =================

    /**
     * 统计订单下未作废的运单数量 */
    @Select("SELECT COUNT(*) FROM t_waybill WHERE order_id = #{orderId} AND waybill_status <> 50")
    int countEffectiveWaybill(@Param("orderId") Long orderId);

    /**
     * 写订单取消操作日志 */
    @Insert("INSERT INTO t_data_tracer (data_tracer_id, business_id, business_type, business_type_desc, " +
            "operate_type, operate_type_desc, operate_content, operator_id, operator_name, " +
            "operator_type, operator_type_desc, create_time, update_time) " +
            "VALUES (#{tracerId}, #{orderId}, 7, '订单', 4, '作废订单', '作废订单', #{operatorId}, #{operatorName}, 1, '员工', NOW(), NOW())")
    int insertCancelTracer(@Param("tracerId") Long tracerId, @Param("orderId") Long orderId,
                             @Param("operatorId") Long operatorId, @Param("operatorName") String operatorName);

    /**
     * 取消订单：带状态守卫，防止并发覆盖 */
    @Update("UPDATE t_order SET status = 70 WHERE order_id = #{orderId} " +
            "AND deleted_flag = 0 AND status NOT IN (60, 70)")
    int cancelIfAllowed(@Param("orderId") Long orderId);

    @Select("SELECT * FROM t_order_goods WHERE order_id = #{orderId}")
    List<OrderGoodsDO> selectGoodsByOrderId(@Param("orderId") String orderId);

    @Insert("INSERT INTO t_order_goods (order_goods_id, order_id, goods_name, goods_type, goods_quantity, goods_unit, remark) " +
            "VALUES (#{orderGoodsId}, #{orderId}, #{goodsName}, #{goodsType}, #{goodsQuantity}, #{goodsUnit}, #{remark})")
    int insertGoods(OrderGoodsDO goods);

    @Update("UPDATE t_order_goods SET goods_name = #{goodsName}, goods_type = #{goodsType}, " +
            "goods_quantity = #{goodsQuantity}, goods_unit = #{goodsUnit}, remark = #{remark} " +
            "WHERE order_goods_id = #{orderGoodsId}")
    int updateGoods(OrderGoodsDO goods);

    @Delete("DELETE FROM t_order_goods WHERE order_goods_id = #{orderGoodsId}")
    int deleteGoods(@Param("orderGoodsId") Long orderGoodsId);

    @Select("<script>" +
            "SELECT DISTINCT wg.goods_name FROM t_waybill_goods wg " +
            "JOIN t_waybill w ON w.waybill_id = wg.waybill_id " +
            "WHERE w.waybill_status != 50 AND wg.order_goods_id IN " +
            "<foreach collection='ids' item='id' open='(' separator=',' close=')'>#{id}</foreach>" +
            "</script>")
    List<String> selectOccupiedGoodsNames(@Param("ids") List<Long> ids);

    @Select("SELECT * FROM t_order_path WHERE order_id = #{orderId}")
    List<OrderPathDO> selectPathByOrderId(@Param("orderId") String orderId);

    @Delete("DELETE FROM t_order_path WHERE order_id = #{orderId}")
    int deletePathByOrderId(@Param("orderId") String orderId);

    @Insert("<script>" +
            "INSERT INTO t_order_path (order_path_id, order_id, type, province, province_name, city, city_name, " +
            "district, district_name, address, contact_name, contact_phone, longitude, latitude) VALUES " +
            "<foreach collection='list' item='p' separator=','>" +
            "(#{p.orderPathId}, #{p.orderId}, #{p.type}, #{p.province}, #{p.provinceName}, #{p.city}, #{p.cityName}, " +
            "#{p.district}, #{p.districtName}, #{p.address}, #{p.contactName}, #{p.contactPhone}, #{p.longitude}, #{p.latitude})" +
            "</foreach></script>")
    int insertPathBatch(@Param("list") List<OrderPathDO> list);

    /**
     * 订单已分配的货物总量（排除作废运单） */
    @Select("SELECT COALESCE(SUM(wg.goods_quantity), 0) FROM t_waybill_goods wg " +
            "JOIN t_waybill w ON w.waybill_id = wg.waybill_id " +
            "WHERE wg.order_id = #{orderId} AND w.waybill_status <> 50")
    BigDecimal sumAllocatedQuantity(@Param("orderId") Long orderId);

    /**
     * 司机是否存在且属于该企业 */
    @Select("SELECT COUNT(*) FROM t_driver WHERE driver_id = #{id} AND enterprise_id = #{enterpriseId}")
    int countDriver(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);

    /**
     * 车辆是否存在且属于该企业 */
    @Select("SELECT COUNT(*) FROM t_vehicle WHERE vehicle_id = #{id} AND enterprise_id = #{enterpriseId}")
    int countVehicle(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);

    /**
     * 车队是否存在且属于该企业 */
    @Select("SELECT COUNT(*) FROM t_fleet WHERE fleet_id = #{id} AND enterprise_id = #{enterpriseId}")
    int countFleet(@Param("id") Long id, @Param("enterpriseId") Long enterpriseId);
}