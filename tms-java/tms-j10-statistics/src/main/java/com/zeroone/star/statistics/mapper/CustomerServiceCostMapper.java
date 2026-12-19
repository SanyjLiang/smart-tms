package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.query.j10.customer_service.cost.customerServiceCostQuery;
import com.zeroone.star.project.vo.j10.customer_service.cost.CustomerServiceCostVO;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * <p>
 * 描述：客服成本统计数据访问
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Mapper
public interface CustomerServiceCostMapper {

    /**
     * 根据企业ID和角色编码查询角色ID。
     * <p>
     * 调用方需保证同一企业下角色编码唯一。未找到角色时返回 {@code null}。
     * </p>
     *
     * @param enterpriseId 企业ID
     * @param roleCode     角色编码，客服成本统计使用 {@code customer_role}
     * @return 角色ID，未找到时返回 {@code null}
     */
    Long getRoleIdByEnterpriseIdAndRoleCode(
            @Param("enterpriseId") Long enterpriseId,
            @Param("roleCode") String roleCode
    );

    /**
     * 查询当前页符合条件的客服ID。
     * <p>
     * 查询会先校验客服属于指定角色和企业，并确认客服在查询月份存在未排除状态的运单，
     * 从而避免无有效数据的客服占用分页名额。
     * </p>
     * <p>
     * {@code pageIndex} 和 {@code pageSize} 均大于0时分页；任一参数不大于0时不分页，
     * 返回全部符合条件的客服ID，供Excel全量导出使用。
     * </p>
     *
     * @param query     查询条件，包含日期、员工ID和排除运单状态
     * @param roleId    客服角色ID
     * @param pageIndex 页码，从1开始；不大于0时不分页
     * @param pageSize  每页条数；不大于0时不分页
     * @return 符合条件的客服ID列表
     */
    List<Long> getCustomerServiceIds(
            @Param("query") customerServiceCostQuery query,
            @Param("roleId") Long roleId,
            @Param("pageIndex") long pageIndex,
            @Param("pageSize") long pageSize
    );

    /**
     * 统计符合当前筛选条件的客服总数。
     * <p>
     * 统计条件与客服ID查询保持一致，不受分页参数影响，用于分页结果的 {@code total}。
     * </p>
     *
     * @param query  查询条件，包含日期、员工ID和排除运单状态
     * @param roleId 客服角色ID
     * @return 符合条件的客服数量
     */
    long countCustomerServiceIds(
            @Param("query") customerServiceCostQuery query,
            @Param("roleId") Long roleId
    );

    /**
     * 按客服ID汇总查询月份内的客服成本数据。
     * <p>
     * 传入的客服ID已经在前序查询中完成角色、企业和有效运单校验，
     * 因此本查询只负责按已确认的客服ID、月份和运单状态进行聚合，
     * 不再重复关联角色表或过滤企业。
     * </p>
     *
     * @param query              查询条件，包含月份和排除运单状态
     * @param customerServiceIds 已确认的客服ID列表
     * @return 每个客服一行成本统计结果
     */
    List<CustomerServiceCostVO> queryCustomerServiceCostByIds(
            @Param("query") customerServiceCostQuery query,
            @Param("customerServiceIds") List<Long> customerServiceIds
    );}
