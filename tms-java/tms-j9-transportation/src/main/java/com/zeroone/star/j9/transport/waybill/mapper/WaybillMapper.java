package com.zeroone.star.j9.transport.waybill.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j9.transport.contract.entity.ContractDO;
import com.zeroone.star.j9.transport.order.entity.OrderDO;
import com.zeroone.star.j9.transport.waybill.entity.DriverDO;
import com.zeroone.star.j9.transport.waybill.entity.EmployeeDO;
import com.zeroone.star.j9.transport.waybill.entity.FleetDO;
import com.zeroone.star.j9.transport.waybill.entity.MaterialCabinetDO;
import com.zeroone.star.j9.transport.waybill.entity.ReceiveOrderDO;
import com.zeroone.star.j9.transport.waybill.entity.ReceiveOrderWaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.ShipperDO;
import com.zeroone.star.j9.transport.waybill.entity.VehicleDO;
import com.zeroone.star.j9.transport.order.entity.OrderPathDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillDO;
import com.zeroone.star.j9.transport.waybill.entity.PayOrderDO;
import com.zeroone.star.j9.transport.order.entity.OrderGoodsDO;
import com.zeroone.star.j9.transport.waybill.entity.WaybillGoodsDO;
import com.zeroone.star.project.query.j9.waybill.WaybillPageQuery;
import com.zeroone.star.project.dto.j9.waybill.WaybillExportVO;
import com.zeroone.star.project.query.j9.waybill.WaybillExportQuery;
import com.zeroone.star.j9.transport.waybill.entity.WaybillSplitTransportDO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;
import java.util.Map;

/**
 * 运单数据访问接口，对应 t_waybill。
 *
 * <p>企业隔离：所有按运单ID进行的写操作和查询都同时限定 enterprise_id。
 * 新增运单所需的订单、订单路线、分段运输、运单号生成也集中放在本 Mapper，
 * 避免再按表拆出多个 Mapper。</p>
 */
@Mapper
public interface WaybillMapper extends BaseMapper<WaybillDO> {

    /**
     * 主键与企业双重限定；事务内锁定运单以串行化同单写操作。
     */
    WaybillDO selectForUpdate(@Param("waybillId") Long waybillId,
                              @Param("enterpriseId") Long enterpriseId);

    /**
     * 只读查询：不锁行，供路线信息等查询接口使用；仍按企业限定归属。
     */
    WaybillDO selectByEnterprise(@Param("waybillId") Long waybillId,
                                 @Param("enterpriseId") Long enterpriseId);

    int updateReceipt(@Param("waybillId") Long waybillId,
                      @Param("enterpriseId") Long enterpriseId,
                      @Param("receiptAttachment") String receiptAttachment);

    int updateRoute(@Param("waybillId") Long waybillId,
                    @Param("enterpriseId") Long enterpriseId,
                    @Param("routeName") String routeName,
                    @Param("distance") Long distance);

    int finishTransport(@Param("waybillId") Long waybillId,
                        @Param("enterpriseId") Long enterpriseId);

    /**
     * 新增运单：按订单ID + 企业查询订单，防止跨企业使用订单。
     */
    OrderDO selectOrderForCreate(@Param("orderId") Long orderId,
                                 @Param("enterpriseId") Long enterpriseId);

    /**
     * 查询订单路线点，用于生成运单路线。
     */
    List<OrderPathDO> selectOrderPaths(@Param("orderId") String orderId);

    /**
     * 插入分段运输地点。
     */
    int insertSplitTransport(@Param("split") WaybillSplitTransportDO split);

    /**
     * 修改运单，运单ID和企业同时限定。
     */
    int updateWaybill(@Param("waybill") WaybillDO waybill,
                      @Param("enterpriseId") Long enterpriseId);

    /**
     * 修改审核状态，运单ID和企业同时限定。
     */
    int updateAuditStatus(@Param("waybillId") Long waybillId,
                          @Param("enterpriseId") Long enterpriseId,
                          @Param("auditStatus") Integer auditStatus);

    /**
     * 锁定运单号规则行，读取参考项目的单号配置。
     */
    Map<String, Object> selectSerialNumberForUpdate(@Param("serialNumberId") Integer serialNumberId);

    int updateSerialNumber(@Param("serialNumberId") Integer serialNumberId,
                           @Param("lastNumber") Long lastNumber,
                           @Param("lastTime") LocalDateTime lastTime);

    Map<String, Object> selectSerialNumberRecord(@Param("serialNumberId") Integer serialNumberId,
                                                 @Param("recordDate") LocalDate recordDate);

    int updateSerialNumberRecord(@Param("serialNumberId") Integer serialNumberId,
                                 @Param("recordDate") LocalDate recordDate,
                                 @Param("lastNumber") Long lastNumber,
                                 @Param("lastTime") LocalDateTime lastTime,
                                 @Param("count") Integer count);

    int insertSerialNumberRecord(@Param("serialNumberId") Integer serialNumberId,
                                 @Param("recordDate") LocalDate recordDate,
                                 @Param("lastNumber") Long lastNumber,
                                 @Param("lastTime") LocalDateTime lastTime,
                                 @Param("count") Integer count);

    /**
     * 按主键读取两个详情接口共用的运单基本数据。
     *
     * @param waybillId 运单主键
     * @return 运单记录。查无记录时返回 {@code null}
     */
    WaybillDO selectWaybillById(@Param("waybillId") Long waybillId,
                                @Param("enterpriseId") Long enterpriseId);

    /**
     * 读取运单关联订单的订单号、订单类型和负责人 ID。
     *
     * @param orderId 运单记录中的订单主键
     * @return 订单基本信息。查无记录时返回 {@code null}
     */
    OrderDO selectOrderById(@Param("orderId") Long orderId);

    /**
     * 批量读取列表使用的订单号、地点、柜型和人员关联字段。
     *
     * @param orderIds 当前页运单关联的订单主键
     * @return 订单记录。ID 集合为空或查无记录时返回空列表
     */
    List<OrderDO> selectOrdersByIds(@Param("orderIds") List<Long> orderIds);

    /**
     * 读取运单详情的货物明细，按货物明细主键排序。
     *
     * @param waybillId 运单主键
     * @return 货物明细。查无记录时返回空列表
     */
    List<WaybillGoodsDO> selectGoodsByWaybillId(@Param("waybillId") Long waybillId);

    /**
     * 读取货主简称和全称，供两个详情接口分别使用。
     *
     * @param shipperId 运单记录中的货主主键
     * @return 货主记录。查无记录时返回 {@code null}
     */
    ShipperDO selectShipperById(@Param("shipperId") Long shipperId);

    /**
     * 读取运单关联司机的姓名和联系电话。
     *
     * @param driverId 运单记录中的司机主键
     * @return 司机记录。查无记录时返回 {@code null}
     */
    DriverDO selectDriverById(@Param("driverId") Long driverId);

    /**
     * 读取运单关联车辆的车牌号。
     *
     * @param vehicleId 运单记录中的车辆主键
     * @return 车辆记录。查无记录时返回 {@code null}
     */
    VehicleDO selectVehicleById(@Param("vehicleId") Long vehicleId);

    /**
     * 读取运单关联车队的名称。
     *
     * @param fleetId 运单记录中的车队主键
     * @return 车队记录。查无记录时返回 {@code null}
     */
    FleetDO selectFleetById(@Param("fleetId") Long fleetId);

    /**
     * 读取订单负责人的姓名，用于运单详情的销售姓名。
     *
     * @param employeeId 订单记录中的负责人 ID
     * @return 员工记录。查无记录时返回 {@code null}
     */
    EmployeeDO selectEmployeeById(@Param("employeeId") Long employeeId);

    /**
     * 批量读取货主简称和客服 ID。
     *
     * @param ids 当前页运单关联的货主主键
     * @return 匹配的货主记录
     */
    List<ShipperDO> selectShippersByIds(@Param("ids") List<Long> ids);

    /**
     * 批量读取司机姓名。
     *
     * @param ids 当前页运单关联的司机主键
     * @return 匹配的司机记录
     */
    List<DriverDO> selectDriversByIds(@Param("ids") List<Long> ids);

    /**
     * 批量读取车牌号。
     *
     * @param ids 当前页运单关联的车辆主键
     * @return 匹配的车辆记录
     */
    List<VehicleDO> selectVehiclesByIds(@Param("ids") List<Long> ids);

    /**
     * 批量读取车队名称。
     *
     * @param ids 当前页运单关联的车队主键
     * @return 匹配的车队记录
     */
    List<FleetDO> selectFleetsByIds(@Param("ids") List<Long> ids);

    /**
     * 批量读取调度、销售和客服的姓名。
     *
     * @param ids 关联订单及货主资料中的员工主键
     * @return 匹配的员工记录
     */
    List<EmployeeDO> selectEmployeesByIds(@Param("ids") List<Long> ids);

    /**
     * 批量读取订单关联的柜型名称。
     *
     * @param ids 关联订单中的柜型主键
     * @return 匹配的柜型记录
     */
    List<MaterialCabinetDO> selectMaterialCabinetsByIds(@Param("ids") List<Long> ids);

    /**
     * 分页查询符合条件的运单，按创建时间和运单主键倒序排列。
     *
     * @param page MyBatis-Plus 分页参数，由请求页码和每页条数构建
     * @param query 与费用统计共用的运单筛选条件
     * @param enterpriseId 当前登录用户的企业 ID
     * @return 仅映射运单表字段的分页结果，跨表展示资料由业务层补齐
     */
    IPage<WaybillDO> selectWaybillPage(
            Page<WaybillDO> page,
            @Param("query") WaybillPageQuery query,
            @Param("enterpriseId") Long enterpriseId);

    /**
     * 批量读取当前页运单关联的非空合同附件。
     *
     * @param waybillIds 当前页运单主键
     * @return 同企业且未逻辑删除的合同记录，包含运单主键、合同状态和原始附件字段
     */
    List<ContractDO> selectContractsByWaybillIds(
            @Param("waybillIds") List<Long> waybillIds);

    /**
     * 批量读取运单与收款单的关联关系，供列表按运单归集收款单号。
     *
     * @param waybillIds 当前页运单主键
     * @return 指向同企业且未逻辑删除收款单的关联记录
     */
    List<ReceiveOrderWaybillDO> selectReceiveOrderWaybillsByWaybillIds(
            @Param("waybillIds") List<Long> waybillIds);

    /**
     * 读取关联收款单的单号和核销状态。
     *
     * @param receiveOrderIds 从运单和收款单关联记录中取得的收款单主键
     * @return 未逻辑删除的收款单记录。ID 集合为空或查无记录时返回空列表
     */
    List<ReceiveOrderDO> selectReceiveOrdersByIds(
            @Param("receiveOrderIds") List<Long> receiveOrderIds);

    /* ===== 以下为费用结算/作废运单的数据操作（w）===== */


    /** 按企业读取运单关联，供上层按订单、运单的固定顺序取得锁。 */
    WaybillDO selectOperationWaybill(@Param("waybillId") Long waybillId,
                                    @Param("enterpriseId") Long enterpriseId);

    /** 事务内锁定本企业运单，取得锁后重新校验业务状态。 */
    WaybillDO selectWaybillForUpdate(@Param("waybillId") Long waybillId,
                                    @Param("enterpriseId") Long enterpriseId);

    /** 锁定未删除的关联订单，费用、申请及作废统一先取得订单锁。 */
    OrderDO selectOrderForUpdate(@Param("orderId") Long orderId,
                                @Param("enterpriseId") Long enterpriseId);

    /** 仅更新费用汇总和利润，不覆盖其他运单属性。 */
    int updateCostSummary(@Param("waybill") WaybillDO waybill,
                          @Param("enterpriseId") Long enterpriseId);

    /** 仅写入上层已核算的付款状态，不在DAO中推导业务状态。 */
    int updatePayStatus(@Param("waybill") WaybillDO waybill,
                        @Param("enterpriseId") Long enterpriseId);

    /** 条件作废；审批撤销和订单重算必须由上层在同一业务流程中执行。 */
    int updateCancelStatus(@Param("waybillId") Long waybillId,
                           @Param("enterpriseId") Long enterpriseId,
                           @Param("expectedStatus") Integer expectedStatus);

    List<OrderGoodsDO> selectOrderGoodsForUpdate(@Param("orderId") Long orderId,
                                                @Param("enterpriseId") Long enterpriseId);

    List<WaybillGoodsDO> selectAllocatedGoodsForUpdate(@Param("orderId") Long orderId,
                                                      @Param("enterpriseId") Long enterpriseId);

    int updateOrderSchedule(@Param("orderId") Long orderId, @Param("enterpriseId") Long enterpriseId,
                             @Param("scheduleFlag") boolean scheduleFlag);

    /**
     * 修改箱号和铅封号，运单ID和企业同时限定。
     */
    int updateLeadSealContainer(@Param("waybillId") Long waybillId,
                                @Param("enterpriseId") Long enterpriseId,
                                @Param("containerNumber") String containerNumber,
                                @Param("leadSealNumber") String leadSealNumber);

    /**
     * 导出运单：按筛选条件查询运单及关联信息，返回导出行（时间已格式化）。
     *
     * @param query 导出筛选条件，含企业ID（由 Service 注入）
     * @return 导出行列表
     */
    List<WaybillExportVO> selectExportList(@Param("query") WaybillExportQuery query);
}
