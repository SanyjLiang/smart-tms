package com.zeroone.star.statistics.mapper;

import com.zeroone.star.project.dto.j10.customer.CustomerMonthlyCountDTO;
import com.zeroone.star.project.vo.j10.customer.CustomerOrderRowVO;
import com.zeroone.star.statistics.enums.CustomerOrderStatisticTypeEnum;
import org.apache.ibatis.annotations.Mapper;
import org.apache.ibatis.annotations.Param;

import java.util.List;

/**
 * 客户新增 和 客户下单 相关的mapper
 *
 * @author Jacobzp
 */
@Mapper
public interface CustomerStatisticsMapper {

    /**
     * <p>根据年月统计新增客户数量</p>
     * <p>
     *     SELECT DATE_FORMAT(s.create_time, '%Y-%m') AS `month`,
     *              COUNT(*)                            AS `count`
     *       FROM t_shipper s
     *       WHERE s.enterprise_id = #{enterpriseId}
     *         AND s.deleted_flag = 0
     *         AND YEAR(s.create_time) = #{year}
     *         AND s.manager_id IN #{managerIds}
     *       GROUP BY `month`;
     * </p>
     */
    List<CustomerMonthlyCountDTO> countNewCustomersByMonth(@Param("enterpriseId") long enterpriseId,
                                                           @Param("year") int year,
                                                           @Param("managerIds") List<Long> managerIds);

    /**
     * <p>根据关键词统计客户总数</p>
     * <p>
     *     keywordPattern 为 null 时，统计该企业所有未删除的客户：
     *     SELECT COUNT(*)
     *        FROM t_shipper s
     *        WHERE s.enterprise_id = #{enterpriseId}
     *        AND s.deleted_flag = 0;
     * </p>
     * <p>
     *     keywordPattern 不为 null 时：
     *     SELECT COUNT(*)
     *     FROM t_shipper s
     *     WHERE s.enterprise_id = #{enterpriseId}
     *        AND s.deleted_flag = 0
     *        AND (
     *            s.short_name LIKE '%#{keywordPattern}%' ESCAPE '!'
     *            OR s.consignor LIKE '%#{keywordPattern}%' ESCAPE '!'
     *        );
     * </p>
     */
    long countCustomerOrderShippers(@Param("enterpriseId") long enterpriseId,
                                    @Param("keywordPattern") String keywordPattern);

    /**
     * <p>分页查询客户 订单/运单 数据</p>
     * <p>
     *     查询客户订单数据：
     *     SELECT s.shipper_id,
     *        s.short_name,
     *        DATE_FORMAT(a.activity_time, '%Y-%m') AS month_key,
     *        COUNT(a.activity_time)                AS month_count
     *     FROM (SELECT s.shipper_id, s.short_name
     *       FROM t_shipper s
     *       WHERE s.enterprise_id = #{enterpriseId}
     *         AND s.deleted_flag = 0
     *       ORDER BY s.shipper_id
     *       LIMIT #{limit} OFFSET #{offset}) s
     *          LEFT JOIN (SELECT shipper_id, create_time AS activity_time
     *                     FROM t_order
     *                     WHERE enterprise_id = #{enterpriseId}
     *                       AND deleted_flag = 0
     *                       AND YEAR(create_time) = #{year}) a ON a.shipper_id = s.shipper_id
     *     GROUP BY s.shipper_id, s.short_name, month_key
     *     ORDER BY s.shipper_id, month_key;
     * </p>
     * <p>
     *     查询客户运单数据：
     *     SELECT s.shipper_id,
     *        s.short_name,
     *        DATE_FORMAT(a.activity_time, '%Y-%m') AS month_key,
     *        COUNT(a.activity_time)                AS month_count
     *     FROM (SELECT s.shipper_id, s.short_name
     *       FROM t_shipper s
     *       WHERE s.enterprise_id = #{enterpriseId}
     *         AND s.deleted_flag = 0
     *       ORDER BY s.shipper_id
     *       LIMIT #{limit} OFFSET #{offset}) s
     *          LEFT JOIN (SELECT shipper_id, load_time AS activity_time
     *                      FROM t_waybill
     *                      WHERE enterprise_id = #{enterpriseId}
     *                        AND waybill_status != 50
     *                        AND YEAR(load_time) = #{year} ) a ON a.shipper_id = s.shipper_id
     *     GROUP BY s.shipper_id, s.short_name, month_key
     *     ORDER BY s.shipper_id, month_key;
     * </p>
     * <p>如果传入了 keywordPattern，还会在 where 中添加模糊查询条件</p>
     */
    List<CustomerOrderRowVO> queryCustomerOrderPage(@Param("enterpriseId") long enterpriseId,
                                                   @Param("year") int year,
                                                   @Param("keywordPattern") String keywordPattern,
                                                   @Param("statisticType") CustomerOrderStatisticTypeEnum statisticType,
                                                   @Param("limit") long limit,
                                                   @Param("offset") long offset);

    /**
     * <p>查询客户 订单/运单 数据</p>
     * <p>这个和 queryCustomerOrderPage 基本一致，但是是全量查询，没有分页</>
     */
    List<CustomerOrderRowVO> queryCustomerOrderExportRows(@Param("enterpriseId") long enterpriseId,
                                                          @Param("year") int year,
                                                          @Param("keywordPattern") String keywordPattern,
                                                          @Param("statisticType") CustomerOrderStatisticTypeEnum statisticType);

    /**
     * <p>统计是所有符合筛选条件的客户，每个月合计 订单/运单 的笔数</p>
     * <p>
     *     查询客户订单数据：
     *     SELECT DATE_FORMAT(a.activity_time, '%Y-%m') AS `month`,
     *        COUNT(*)                              AS `count`
     *     FROM t_shipper s
     *          INNER JOIN (SELECT shipper_id, create_time AS activity_time
     *                      FROM t_order
     *                      WHERE enterprise_id = #{enterpriseId}
     *                        AND deleted_flag = 0
     *                        AND YEAR(create_time) = #{year}) a ON a.shipper_id = s.shipper_id
     *     WHERE s.enterprise_id = #{enterpriseId}
     *       AND s.deleted_flag = 0
     *     GROUP BY `month`;
     * </p>
     * <p>
     *     查询客户运单数据：
     *     SELECT DATE_FORMAT(a.activity_time, '%Y-%m') AS `month`,
     *        COUNT(*)                              AS `count`
     *     FROM t_shipper s
     *          INNER JOIN (SELECT shipper_id, load_time AS activity_time
     *                      FROM t_waybill
     *                      WHERE enterprise_id = #{enterpriseId}
     *                        AND waybill_status != 50
     *                        AND YEAR(load_time) = #{year}) a ON a.shipper_id = s.shipper_id
     *     WHERE s.enterprise_id = #{enterpriseId}
     *       AND s.deleted_flag = 0
     *     GROUP BY `month`;
     * </p>
     * <p>如果传入了 keywordPattern，还会在 where 中添加模糊查询条件</p>
     */
    List<CustomerMonthlyCountDTO> countCustomerOrderTotals(@Param("enterpriseId") long enterpriseId,
                                                           @Param("year") int year,
                                                           @Param("keywordPattern") String keywordPattern,
                                                           @Param("statisticType") CustomerOrderStatisticTypeEnum statisticType);

}
