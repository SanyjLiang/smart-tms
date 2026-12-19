package com.zeroone.star.statistics.service.impl;

import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j10.customer_service.cost.customerServiceCostQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j10.customer_service.cost.CustomerServiceCostExportVo;
import com.zeroone.star.project.vo.j10.customer_service.cost.CustomerServiceCostVO;
import com.zeroone.star.statistics.mapper.CustomerServiceCostMapper;
import com.zeroone.star.statistics.service.CustomerServiceCostService;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.http.ContentDisposition;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Service;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.math.BigDecimal;
import java.math.RoundingMode;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

/**
 * <p>
 * 描述：客服成本统计业务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j10组
 * @version 1.0.0
 */
@Service
public class CustomerServiceCostServiceImpl implements CustomerServiceCostService {
    private static final Long TEST_ENTERPRISE_ID = 1L;
    private static final String CUSTOMER_SERVICE_ROLE_CODE = "customer_role";
    private static final int EXCLUDED_WAYBILL_STATUS = 50;

    @Resource
    private UserHolder userHolder;
    @Resource
    private CustomerServiceCostMapper customerServiceCostMapper;
    @Resource
    private ExcelComponent excelComponent;

    @Override
    public JsonVO<PageDTO<CustomerServiceCostVO>> queryCustomerServiceCost(customerServiceCostQuery query) {
        Long roleId = getCustomerServiceRoleId();
        //todo 获取运单排除的状态
        query.setExcludeWaybillStatus(EXCLUDED_WAYBILL_STATUS);

        // 符合条件的客服总数
        long total = countQualifiedCustomerServiceIds(query, roleId);

        long pageIndex = (query.getPageIndex() == 0 || query.getPageSize() == 0) ? 1L : query.getPageIndex();
        long pageSize  = (query.getPageIndex() == 0 || query.getPageSize() == 0) ? 10L : query.getPageSize();

        List<Long> customerServiceIds = queryQualifiedCustomerServiceIds(
                query,
                roleId,
                pageIndex,
                pageSize);

        PageDTO<CustomerServiceCostVO> customerServiceCostPage = new PageDTO<>();
        customerServiceCostPage.setPageIndex(pageIndex);
        customerServiceCostPage.setPageSize(pageSize);
        customerServiceCostPage.setTotal(total);
        customerServiceCostPage.setPages((total + pageSize - 1) / pageSize);
        customerServiceCostPage.setRows(Collections.emptyList());

        if (customerServiceIds.isEmpty()) {
            return JsonVO.success(customerServiceCostPage);
        }

        List<CustomerServiceCostVO> customerServiceCostVOS =
                customerServiceCostMapper.queryCustomerServiceCostByIds(query, customerServiceIds);
        if (customerServiceCostVOS == null || customerServiceCostVOS.isEmpty()) {
            return JsonVO.success(customerServiceCostPage);
        }

        calculateProfitAndProfitRate(customerServiceCostVOS);
        customerServiceCostPage.setRows(customerServiceCostVOS);
        return JsonVO.success(customerServiceCostPage);
    }

    @Override
    public List<CustomerServiceCostVO> queryAllCustomerServiceCost(customerServiceCostQuery query) {
        Long roleId = getCustomerServiceRoleId();
        query.setEmployeeId(null);
        //todo 获取运单排除的状态
        query.setExcludeWaybillStatus(EXCLUDED_WAYBILL_STATUS);

        List<Long> customerServiceIds =
                queryQualifiedCustomerServiceIds(
                        query,
                        roleId,
                        0,
                        0);
        if (customerServiceIds.isEmpty()) {
            return Collections.emptyList();
        }

        List<CustomerServiceCostVO> CustomerServiceCostVOS =
                customerServiceCostMapper.queryCustomerServiceCostByIds(
                        query, customerServiceIds);
        calculateProfitAndProfitRate(CustomerServiceCostVOS);
        return CustomerServiceCostVOS;
    }

    @Override
    public ResponseEntity<byte[]> exportCustomerServiceCostExcel(customerServiceCostQuery query) {
        List<CustomerServiceCostVO> customerServiceCostList = queryAllCustomerServiceCost(query);

        if (customerServiceCostList == null || customerServiceCostList.isEmpty()) {
            return ResponseEntity.noContent().build();
        }

        List<CustomerServiceCostExportVo> exportList = new ArrayList<>(customerServiceCostList.size());
        for (CustomerServiceCostVO customerServiceCost : customerServiceCostList) {
            CustomerServiceCostExportVo exportVo = new CustomerServiceCostExportVo();
            BeanUtils.copyProperties(customerServiceCost, exportVo);
            exportList.add(exportVo);
        }

        try (ByteArrayOutputStream outputStream = new ByteArrayOutputStream()) {
            excelComponent.export(
                    "sheet",
                    outputStream,
                    CustomerServiceCostExportVo.class,
                    exportList
            );

            byte[] excelBytes = outputStream.toByteArray();
            HttpHeaders headers = new HttpHeaders();
            headers.setContentType(MediaType.parseMediaType(
                    "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"));
            headers.setContentDisposition(ContentDisposition.attachment()
                    .filename("客服成本统计.xlsx", StandardCharsets.UTF_8)
                    .build());
            headers.setContentLength(excelBytes.length);
            return ResponseEntity.ok()
                    .headers(headers)
                    .body(excelBytes);
        } catch (IOException e) {
            throw new RuntimeException("导出客服成本统计信息Excel表出错", e);
        }
    }

    /**
     * 查询符合当前筛选条件的客服ID。
     * <p>
     * 筛选条件包含角色、查询月份、运单状态和可选的员工ID，与后续成本统计VO查询保持一致，
     * 避免没有有效运单的客服占用分页名额。
     * </p>
     * <p>
     * 特殊说明：{@code pageIndex} 和 {@code pageSize} 均大于0时执行分页查询；
     * 任一参数不大于0时不分页，查询全部符合条件的客服ID，适用于Excel全量导出。
     * </p>
     *
     * @param query        统计筛选条件
     * @param roleId       客服角色ID
     * @param pageIndex    页码，从1开始；不大于0时不分页
     * @param pageSize     每页条数；不大于0时不分页
     * @return 符合条件的客服ID列表
     */
    private List<Long> queryQualifiedCustomerServiceIds(
            customerServiceCostQuery query,
            Long roleId,
            long pageIndex,
            long pageSize) {
        return customerServiceCostMapper.getCustomerServiceIds(
                query,
                roleId,
                pageIndex,
                pageSize
        );
    }

    /**
     * 统计符合当前筛选条件的客服总数。
     * <p>
     * 统计条件与客服ID查询保持一致，不受分页参数影响。
     * </p>
     *
     * @param query        统计筛选条件
     * @param roleId       客服角色ID
     * @return 符合条件的客服数量
     */
    private long countQualifiedCustomerServiceIds(customerServiceCostQuery query, Long roleId) {
        return customerServiceCostMapper.countCustomerServiceIds(query, roleId);
    }

    /**
     * 获取当前企业的客服角色ID。
     * <p>
     * 根据企业ID和客服角色编码查询唯一角色。当前企业ID暂时固定为1，
     * 后续切换为登录用户所属企业。
     * </p>
     *
     * @return 客服角色ID
     */
    private Long getCustomerServiceRoleId() {
        // Long enterpriseId = userHolder.getCurrentUser().getEnterpriseId();
        Long enterpriseId = TEST_ENTERPRISE_ID;
        return customerServiceCostMapper.getRoleIdByEnterpriseIdAndRoleCode(
                enterpriseId,
                CUSTOMER_SERVICE_ROLE_CODE
        );
    }

    /**
     * 计算并填充客服成本的利润与利润率
     * <p>
     * 利润 = 收款金额 - 应付金额 - 税费
     * 利润率 = 利润 / 收款金额 × 100，收款金额为 0 时利润率记为 0。
     * </p>
     *
     * @param customerServiceCostList 客服成本数据
     */
    private void calculateProfitAndProfitRate(List<CustomerServiceCostVO> customerServiceCostList) {
        if (customerServiceCostList == null || customerServiceCostList.isEmpty()) {
            return;
        }
        for (CustomerServiceCostVO customerServiceCost : customerServiceCostList) {
            BigDecimal receiveAmount = zeroIfNull(customerServiceCost.getReceiveAmount());
            BigDecimal payableAmount = zeroIfNull(customerServiceCost.getPayableAmount());
            BigDecimal taxAmount = zeroIfNull(customerServiceCost.getTaxAmount());

            // 利润 = 收款 - 应付 - 税费
            BigDecimal profitAmount = receiveAmount
                    .subtract(payableAmount)
                    .subtract(taxAmount)
                    .setScale(2, RoundingMode.HALF_UP);
            customerServiceCost.setProfitAmount(profitAmount);

            // 利润率 = 利润 / 收款 × 100，收款为 0 时为 0
            if (receiveAmount.compareTo(BigDecimal.ZERO) > 0) {
                BigDecimal profitRate = profitAmount
                        .multiply(BigDecimal.valueOf(100))
                        .divide(receiveAmount, 2, RoundingMode.HALF_UP);
                customerServiceCost.setProfitRate(profitRate);
            } else {
                customerServiceCost.setProfitRate(BigDecimal.ZERO);
            }
        }
    }

    /**
     * 金额为空时按 0 处理
     */
    private BigDecimal zeroIfNull(BigDecimal amount) {
        return amount == null ? BigDecimal.ZERO : amount;
    }
}
