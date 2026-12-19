package com.zeroone.star.j9.transport.order;

import com.zeroone.star.j9.transport.order.service.OrderService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.j9.transport.order.service.OrderService;
import java.util.function.Function;
import lombok.RequiredArgsConstructor;
import com.zeroone.star.project.dto.j9.order.OrderAddDTO;
import com.zeroone.star.project.dto.j9.order.OrderAssignDriverDTO;
import com.zeroone.star.project.dto.j9.order.OrderBatchShipperDTO;
import com.zeroone.star.project.dto.j9.order.OrderGoodsUpdateDTO;
import com.zeroone.star.project.dto.j9.order.OrderUpdateDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j9.order.OrderApis;
import com.zeroone.star.j9.transport.order.service.OrderService;
import jakarta.annotation.Resource;
import com.zeroone.star.project.query.j9.order.OrderPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j9.order.OrderDetailVO;
import com.zeroone.star.project.vo.j9.order.OrderImportResultVO;
import com.zeroone.star.project.vo.j9.order.OrderListVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.time.LocalDateTime;
import java.time.format.DateTimeFormatter;
import lombok.RequiredArgsConstructor;
import lombok.extern.slf4j.Slf4j;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.http.HttpHeaders;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestPart;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.multipart.MultipartFile;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;


/**
 * <p>描述：订单管理接口实现，保留各成员负责的订单接口</p>
 * <p>版权：&copy;01星球</p>
 *
 * @author j9
 * @version 1.0.0
 */
@Slf4j
@RestController
@RequiredArgsConstructor
@RequestMapping("/order")
@Tag(name = "订单管理", description = "订单新增、查询、分配司机、修改、取消、批量修改货主及导入导出")
public class OrderController implements OrderApis {
    private final OrderService orderService;
    private final UserHolder userHolder;

    private static final String EXCEL_MEDIA_TYPE =
            "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";

    private static final DateTimeFormatter FILE_TIME_FORMATTER =
            DateTimeFormatter.ofPattern("yyyyMMddHHmmss");

    @Override
    @PostMapping("/assign-driver")
    @Operation(summary = "分配司机", description = "给订单分配司机与车辆，生成运单")
    public JsonVO<Boolean> assignDriver(@Valid @RequestBody OrderAssignDriverDTO dto) {
        orderService.assignDriver(dto);
        return JsonVO.success(Boolean.TRUE);
    }

    @Override
    @PutMapping("/modify-order")
    @Operation(summary = "修改订单", description = "修改订单基础信息、路线与货物")
    public JsonVO<Boolean> updateOrder(@Valid @RequestBody OrderUpdateDTO dto) {
        orderService.updateOrder(dto);
        return JsonVO.success(Boolean.TRUE);
    }

    @Override
    @PostMapping("/modify-goods")
    @Operation(summary = "修改货物", description = "整体覆盖订单的货物明细")
    public JsonVO<Boolean> updateGoods(@Valid @RequestBody OrderGoodsUpdateDTO dto) {
        orderService.updateGoods(dto);
        return JsonVO.success(Boolean.TRUE);
    }

    @Override
    @PutMapping("/cancel-order/{orderId}")
    @Operation(summary = "取消订单", description = "根据订单ID取消订单")
    public JsonVO<Boolean> cancelOrder(
            @Parameter(name = "orderId", description = "订单ID", example = "1001", required = true)
            @PathVariable("orderId") Long orderId) {
        if (orderId == null || orderId <= 0) {
            return JsonVO.create(Boolean.FALSE, ResultStatus.PARAMS_INVALID.getCode(), "订单ID必须大于0");
        }
        orderService.cancelOrder(orderId);
        return JsonVO.success(Boolean.TRUE);
    }

    @Override
    @PutMapping("/batch-modify-shipper")
    @Operation(summary = "批量修改货主",
            description = "按订单ID列表把货主统一改为新货主，单次最多100条；"
                    + "已提交应收或已生成收款单的订单不允许修改，整批校验通过后才更新。")
    public JsonVO<Integer> batchModifyShipper(@Valid @RequestBody OrderBatchShipperDTO dto) {
        return JsonVO.success(orderService.batchModifyShipper(dto, currentEnterpriseId()));
    }

    @Override
    @GetMapping(value = "/export", produces = EXCEL_MEDIA_TYPE)
    @Operation(summary = "导出订单",
            description = "按查询条件导出全部匹配订单为 Excel，分页参数忽略；响应头 Content-Disposition 携带文件名。成功返回 xlsx 文件流，失败返回 JSON 错误信息",
            responses = @ApiResponse(responseCode = "200", description = "xlsx 文件流",
                    content = @Content(mediaType = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet",
                            schema = @Schema(type = "string", format = "binary"))))
    public ResponseEntity<byte[]> exportOrders(@Valid @ParameterObject OrderPageQuery query) {
        byte[] content = orderService.exportOrders(query, currentEnterpriseId());
        String fileName = "订单导出_" + LocalDateTime.now().format(FILE_TIME_FORMATTER) + ".xlsx";
        String encoded = URLEncoder.encode(fileName, StandardCharsets.UTF_8).replace("+", "%20");
        return ResponseEntity.ok()
                .header(HttpHeaders.CONTENT_DISPOSITION,
                        "attachment; filename=\"orders.xlsx\"; filename*=UTF-8''" + encoded)
                .contentType(MediaType.parseMediaType(EXCEL_MEDIA_TYPE))
                .body(content);
    }

    @Override
    @PostMapping(value = "/import", consumes = MediaType.MULTIPART_FORM_DATA_VALUE)
    @Operation(summary = "导入订单",
            description = "上传 Excel，按货主名称匹配货主后逐行校验入库；返回成功条数与失败明细。"
                    + "模板表头：订单编号、货主名称、调度员、订单状态、运输类型、提箱地点、装货地点、卸货地点、还箱地点、"
                    + "装货时间、卸货时间、单趟应收、单趟应付、客户联系人、客户订单号、创建人、创建时间；"
                    + "时间格式 yyyy-MM-dd HH:mm:ss。")
    public JsonVO<OrderImportResultVO> importOrders(@RequestPart("file") MultipartFile file) {
        if (file == null || file.isEmpty()) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
        }
        String fileName = file.getOriginalFilename();
        if (fileName == null || !isExcelFile(fileName)) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
        }
        return JsonVO.success(orderService.importOrders(file, currentEnterpriseId()));
    }

    /**
     * 从登录上下文取当前企业ID，取不到时返回 null，由 Service 统一拒绝。
     *
     * @return 当前登录企业ID
     */
    private Long currentEnterpriseId() {
        try {
            UserDTO user = userHolder.getCurrentUser();
            return user == null ? null : user.getEnterpriseId();
        } catch (RuntimeException e) {
            return null;
        }
    }

    /**
     * 判断上传文件是否为 Excel。
     *
     * @param fileName 原始文件名
     * @return 是否为 .xlsx 或 .xls
     */
    private boolean isExcelFile(String fileName) {
        String lowerCaseName = fileName.toLowerCase();
        return lowerCaseName.endsWith(".xlsx") || lowerCaseName.endsWith(".xls");
    }



    /** {@inheritDoc} */
    @Override
    @PostMapping("/add-order")
    @Operation(summary = "新增订单", description = "提交基本信息、货物和路线地点；企业、创建人、订单号及初始状态由服务端确定，三张表在同一事务保存。")
    public JsonVO<Long> addOrder(@Valid @RequestBody OrderAddDTO dto) {
        return execute(user -> orderService.saveOrder(dto, user));
    }

    /** {@inheritDoc} */
    @Override
    @PostMapping("/query-order-page")
    @Operation(summary = "获取订单列表", description = "按登录企业和筛选条件分页查询；页码使用pageIndex并兼容pageNum，结果统一使用PageDTO.rows。日期区间包含首尾日期。")
    public JsonVO<PageDTO<OrderListVO>> queryOrderPage(@Valid @RequestBody OrderPageQuery query) {
        return execute(user -> orderService.listOrderPage(query, user));
    }

    /** {@inheritDoc} */
    @Override
    @GetMapping("/query-order-detail/{orderId}")
    @Operation(summary = "获取订单详情", description = "查询当前企业的未删除订单，返回基本信息、货物和路线地点；费用明细及关联运单由独立接口提供。")
    public JsonVO<OrderDetailVO> getOrderDetail(
            @Parameter(description = "订单ID", example = "190001", required = true)
            @PathVariable("orderId") Long orderId) {
        if (orderId == null || orderId <= 0) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "订单ID必须大于0");
        }
        return execute(user -> orderService.getOrderDetail(orderId, user));
    }

    /** 统一检查登录并包装成功结果，业务及系统异常交给既有GlobalExceptionHandler。 */
    private <T> JsonVO<T> execute(Function<UserDTO, T> action) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(action.apply(user));
    }


}
