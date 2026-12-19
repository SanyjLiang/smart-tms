package com.zeroone.star.statistics.controller;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j10.sale.SalesReceiveFilterDTO;
import com.zeroone.star.project.query.j10.sale.SalesReceiveQuery;
import com.zeroone.star.project.query.j10.sale.SalesTargetQuery;
import com.zeroone.star.project.vo.j10.customer.*;
import com.zeroone.star.project.vo.j10.customer_service.CustomerWaybillCountExportVO;
import com.zeroone.star.project.vo.j10.sale.SalesReceiveVO;
import com.zeroone.star.project.vo.j10.sale.SalesTargetVO;

import com.zeroone.star.project.components.excel.ExcelComponent;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j10.customer.CustomerGrossProfitDetailsDTO;
import com.zeroone.star.project.query.j10.operation.CapitalFlowPageQuery;
import com.zeroone.star.project.query.j10.operation.CapitalFlowSummaryQuery;
import com.zeroone.star.project.query.j10.customer.*;
import com.zeroone.star.project.query.j10.customer.WaitReceiveOrderPageQuery;
import com.zeroone.star.project.query.j10.customer_service.CustomerWaybillCountPageQuery;
import com.zeroone.star.project.query.j10.operation.OilCardRatePageQuery;
import com.zeroone.star.project.query.j10.operation.VehicleWaybillStatisticsPageQuery;
import com.zeroone.star.project.query.j10.sale.SaleAmountQuery;
import com.zeroone.star.project.query.j10.sale.SaleDayStatisticQuery;
import com.zeroone.star.project.query.j10.statistics.CustomerServiceDayStatisticQuery;
import com.zeroone.star.project.query.j10.statistics.ScheduleDayStatisticQuery;
import com.zeroone.star.project.vo.j10.operation.*;
import com.zeroone.star.project.vo.j10.customer_service.CustomerWaybillCountVO;
import com.zeroone.star.project.vo.j10.sale.SaleAmountStatisticVO;
import com.zeroone.star.project.vo.j10.sale.SaleDayStatisticVO;
import com.zeroone.star.project.vo.j10.statistics.CustomerServiceDayStatisticVO;
import com.zeroone.star.project.vo.j10.statistics.ScheduleDayStatisticVO;

import com.zeroone.star.statistics.service.CustomerGrossProfitStatisticsService;
import com.zeroone.star.statistics.service.impl.msCustomerGrossProfitMapper;
import com.zeroone.star.statistics.service.CustomerServiceCostService;
import com.zeroone.star.statistics.enums.CustomerOrderStatisticTypeEnum;
import com.zeroone.star.statistics.service.CapitalFlowService;
import com.zeroone.star.statistics.service.CustomerStatisticsService;
import com.zeroone.star.statistics.service.MultiStatisticsService;
import com.zeroone.star.statistics.service.impl.MsMultiStatisticsConvertMapper;
import com.zeroone.star.statistics.service.operation.ScheduleDayStatisticService;
import com.zeroone.star.statistics.service.waybill.WaybillProfitService;
import com.zeroone.star.statistics.service.SaleAmountStatisticService;
import com.zeroone.star.statistics.service.SaleDayStatisticService;
import com.zeroone.star.statistics.utils.HttpUtils;
import jakarta.annotation.PostConstruct;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;

import java.io.ByteArrayOutputStream;
import java.io.IOException;
import java.net.URLEncoder;
import java.nio.charset.StandardCharsets;
import java.util.List;

import com.zeroone.star.project.j10.StatisticsApis;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import lombok.SneakyThrows;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.http.HttpHeaders;
import org.springframework.http.HttpStatus;
import org.springframework.http.MediaType;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.WebDataBinder;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.InitBinder;
import org.springframework.web.bind.annotation.ModelAttribute;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import com.zeroone.star.project.query.j10.customer_service.cost.customerServiceCostQuery;
import com.zeroone.star.project.vo.j10.customer_service.cost.CustomerServiceCostVO;
import com.zeroone.star.statistics.service.CustomerServiceDayStatisticService;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletRequest;
import jakarta.servlet.http.HttpServletResponse;
import org.springframework.ui.ModelMap;


/**
 * <p>
 * 描述：统计报表控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author j10组
 * @version 1.0.0
 */
@RestController
@RequestMapping("/statistics")
//@Tag(name = "统计报表", description = "统计报表接口")
@RequiredArgsConstructor
public class StatisticsController implements StatisticsApis {

    @Resource
    private com.zeroone.star.statistics.service.SalesStatisticsService salesStatisticsService;

    private static final String XLSX_MEDIA_TYPE = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";

    @Resource
    private CustomerServiceDayStatisticService customerServiceDayStatisticService;

    /**
     * 客户毛利统计
     */
    @Resource
    private CustomerGrossProfitStatisticsService customerGrossProfitStatisticsService;

    @Resource
    private msCustomerGrossProfitMapper msCustomerGrossProfitMapper;
    /**
     * 外调车油卡比例（2）
     * 车辆运单（2）
     * 客户应收（2）
     * 客服日推进（2）
     * 共8个接口的业务service
     */
    private final MultiStatisticsService multiStatisticsService;

    private final CustomerStatisticsService customerStatisticsService;

    private final CapitalFlowService capitalFlowService;

    /**
     * 如果未获得user信息，默认企业ID为 1L
     */
    private final Long defaultEnterpriseId = 2L;

    /**
     * excel组件工具类
     */
    private final ExcelComponent excelComponent;

    /**
     * mapstruct转换器
     */
    private final MsMultiStatisticsConvertMapper msMultiStatisticsConvertMapper;

    /**
     * 获取用户个人信息上下文工具
     */
    private final UserHolder userHolder;

    @Resource
    private WaybillProfitService waybillProfitService;

    @Resource
    private ScheduleDayStatisticService scheduleDayStatisticService;

    @Resource
    private SaleDayStatisticService saleDayStatisticService;

    @Resource
    private SaleAmountStatisticService saleAmountStatisticService;

    /**
     * 企业ID由后端从登录上下文获取，不接受请求参数绑定。
     * 阻止前端通过请求参数给 CustomerNewQuery 的 enterpriseId 赋值。
     */
    @InitBinder("customerNewQuery")
    public void initCustomerNewQueryBinder(WebDataBinder binder) {
        binder.setDisallowedFields("enterpriseId");
    }

    @InitBinder("customerOrderQuery")
    public void initCustomerOrderQueryBinder(WebDataBinder binder) {
        binder.setDisallowedFields("statisticType");
    }

    /**
     * 分页查询待收款订单数据
     * @param query
     * @return
     */
    @Override
    @GetMapping(value = "/wait-receive-order", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取客户应收统计信息（条件+分页）")
    @Tag(name = "客户")
    public JsonVO<PageDTO<WaitReceiveOrderAmountVO>> queryWaitReceiveOrder(@Valid WaitReceiveOrderPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        PageDTO<WaitReceiveOrderAmountVO> pageDTO = multiStatisticsService.statisticsWaitReceiveOrderInfo(query);
        return JsonVO.success(pageDTO);
    }

    /**
     * 导出待收款订单数据
     * @param query
     * @return
     */
    @Override
    @GetMapping(value = "/wait-receive-order/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Operation(summary = "导出客户应收统计信息")
    @SneakyThrows
    @Tag(name = "客户")
    public ResponseEntity<byte[]> exportWaitReceiveOrder(@Valid WaitReceiveOrderPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        //1.查询导出数据
        query.setPageIndex(1);
        query.setPageSize(-1);
        PageDTO<WaitReceiveOrderAmountVO> pageDTO = multiStatisticsService.statisticsWaitReceiveOrderInfo(query);
        List<WaitReceiveOrderAmountVO> rows = pageDTO.getRows();
        List<WaitReceiveOrderAmountExportVO> exportVOList = rows
                .stream()
                .map(msMultiStatisticsConvertMapper::toExportVO)
                .toList();
        //2.获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export("客户应收", out, WaitReceiveOrderAmountExportVO.class, exportVOList);
        byte[] excelData = out.toByteArray();
        //3.关闭资源
        out.close();
        //4.构建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders("客户应收.xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    /**
     * 查询客户新增月统计。
     *
     * @author Jacobzp
     * @param query 年份和销售负责人等查询条件，企业ID由登录上下文获取
     * @return 各月份的新增客户数量
     * @author Jacobzp
     */
    @Override
    @GetMapping(value = "/customer/new/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取客户统计信息（条件）", description = "通过查询参数传入年份和销售负责人；企业ID由登录上下文获取，成功时返回1至12月的新增客户数量。")
    @Tag(name = "客户")
    public JsonVO<CustomerNewStatisticsVO> queryNewCustomers(@Valid @ModelAttribute("customerNewQuery") CustomerNewQuery query) {
        UserDTO user = userHolder.getCurrentUser();

        // 项目开发测试阶段，我就直接默认不论能不能拿到登录用户信息，都直接放行了
        // 后面其实有拦截器拦截未登录的请求
        if(user != null) {
            query.setEnterpriseId(String.valueOf(user.getEnterpriseId()));
        }
//        if (user == null || user.getEnterpriseId() == null) {
//            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
//        } // 如果后面项目有了拦截器的话，这个加上其实更好，当作双重保险，防止拦截器失效

        List<Long> managerIds = List.of();
        if (query.getManagerIdList() != null) {
            try {
                managerIds = query.getManagerIdList().stream().map(Long::valueOf).toList();
            } catch (NumberFormatException e) {
                return JsonVO.create(null, ResultStatus.PARAMS_INVALID);
            }
        }

        return user == null
                ? JsonVO.success(customerStatisticsService.statisticsNewCustomers(
                defaultEnterpriseId, query.getYear(), managerIds)
        ) // 没有获得 user，默认企业ID为defaultEnterpriseId
                : JsonVO.success(customerStatisticsService.statisticsNewCustomers(
                user.getEnterpriseId(), query.getYear(), managerIds)
        );
    }

    /**
     * 查询客户运单月统计，按运单装货时间统计。
     *
     * @author Jacobzp
     * @param query 客户名称、年份和分页等查询条件
     * @return 客户分页数据及符合条件的全部客户月合计
     */
    @Override
    @GetMapping(value = "/customer/waybills/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取运单统计信息（条件+分页）", description = "按装货时间统计，返回客户分页及筛选范围内全部客户的月合计。接口路径决定统计类型，忽略查询参数中的statisticType。")
    @Tag(name = "客户")
    public JsonVO<CustomerOrderStatisticsVO> queryWaybills(@Valid @ModelAttribute("customerOrderQuery") CustomerOrderQuery query) {
        return queryCustomerOrderStatistics(query, CustomerOrderStatisticTypeEnum.WAYBILL);
    }

    /**
     * 查询客户订单月统计，按订单创建时间统计。
     *
     * @author Jacobzp
     * @param query 客户名称、年份和分页等查询条件
     * @return 客户分页数据及符合条件的全部客户月合计
     */
    @Override
    @GetMapping(value = "/customer/orders/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取订单统计信息（条件+分页）", description = "按订单创建时间统计，返回客户分页及筛选范围内全部客户的月合计。接口路径决定统计类型，忽略查询参数中的statisticType。")
    @Tag(name = "客户")
    public JsonVO<CustomerOrderStatisticsVO> queryOrders(@Valid @ModelAttribute("customerOrderQuery") CustomerOrderQuery query) {
        return queryCustomerOrderStatistics(query, CustomerOrderStatisticTypeEnum.ORDER);
    }

    private JsonVO<CustomerOrderStatisticsVO> queryCustomerOrderStatistics(
            CustomerOrderQuery query, CustomerOrderStatisticTypeEnum statisticType) {
        UserDTO user = userHolder.getCurrentUser();

//        if (user == null || user.getEnterpriseId() == null) {
//            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
//        } // 上线前，这个最好去掉注释
//        return JsonVO.success(customerStatisticsService.statisticsCustomerOrders(user.getEnterpriseId(), query, statisticType));

        return user == null
                ? JsonVO.success(customerStatisticsService.statisticsCustomerOrders(defaultEnterpriseId, query, statisticType))
                : JsonVO.success(customerStatisticsService.statisticsCustomerOrders(user.getEnterpriseId(), query, statisticType));
    }

    /**
     * 导出客户订单量或运单量月统计，不分页。
     *
     * @author Jacobzp
     * @param query 客户名称、年份和统计类型等筛选条件
     * @return Excel 文件字节响应
     */
    @Override
    @GetMapping(value = "/customer/orders/export", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "导出客户下单统计信息", description = "通过URL查询参数传入年份、客户关键字及statisticType；导出全部符合条件的客户和合计行，不分页。成功时data为文件下载地址。")
    @Tag(name = "客户")
    public ResponseEntity<byte[]> exportCustomerOrders(
            @ParameterObject @Valid @ModelAttribute CustomerOrderFilterQuery query) {
        UserDTO user = userHolder.getCurrentUser();

//        if (user == null || user.getEnterpriseId() == null) {
//            return ResponseEntity.status(HttpStatus.UNAUTHORIZED).build();
//        } // 上线前，这个最好去掉注释

        CustomerOrderStatisticTypeEnum statisticType = CustomerOrderStatisticTypeEnum.valueOf(query.getStatisticType());
        String reportName = statisticType == CustomerOrderStatisticTypeEnum.ORDER ? "客户订单统计" : "客户运单统计";
        String filename = "%d年%s.xlsx".formatted(query.getYear(), reportName);


//        byte[] workbook = customerStatisticsService.exportCustomerOrders(user.getEnterpriseId(), query, statisticType);
        byte[] workbook = user == null
                ? customerStatisticsService.exportCustomerOrders(defaultEnterpriseId, query, statisticType)
                : customerStatisticsService.exportCustomerOrders(user.getEnterpriseId(), query, statisticType);

        return ResponseEntity.ok()
                .headers(HttpUtils.createHttpHeaders(filename))
                .contentType(MediaType.parseMediaType(XLSX_MEDIA_TYPE))
                .body(workbook);
    }


    /**
     *
     * <p>
     * 查询运营日报
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 17:38:59
     */
    @Override
    @Operation(summary = "获取运营日报统计信息（条件+分页）")
    @GetMapping(value = "/schedule/day/statistic/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Tag(name = "运营")
    public JsonVO<PageDTO<ScheduleDayStatisticVO>> queryScheduleDayStatisticList(
            @Valid ScheduleDayStatisticQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(scheduleDayStatisticService.query(query, user.getEnterpriseId()));
    }

    /**
     *
     * <p>
     * 导出运营日报
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 17:46:59
     */
    @Override
    @Operation(summary = "导出运营日报统计信息")
    @GetMapping(value = "/schedule/day/statistic/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Tag(name = "运营")
    public ResponseEntity<byte[]> exportScheduleDayStatisticList(@Valid ScheduleDayStatisticQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED).build();
        }
        return scheduleDayStatisticService.export(query, user.getEnterpriseId());
    }

    /**
     *
     * <p>
     * 查询运单利润
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 19:06:07
     */
    @Override
    @Operation(summary = "获取运单利润统计信息（条件+分页）")
    @GetMapping(value = "/waybill/profit/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Tag(name = "运营")
    public JsonVO<PageDTO<com.zeroone.star.project.vo.j10.statistics.WaybillProfitVO>> queryWaybillProfitList(
            @Valid com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(waybillProfitService.query(query, user.getEnterpriseId()));
    }

    /**
     *
     * <p>
     * 导出运单利润
     * </p>
     *
     * @author RecursiveEcho
     * @time 11/18 19:09:57
     */
    @Override
    @Operation(summary = "导出运单利润统计信息")
    @GetMapping(value = "/waybill/profit/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Tag(name = "运营")
    public ResponseEntity<byte[]> exportWaybillProfitList(
            @Valid com.zeroone.star.project.query.j10.statistics.WaybillProfitQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED).build();
        }
        return waybillProfitService.export(query, user.getEnterpriseId());
    }

    /**
     * 查询客服日报
     * @param query 查询条件
     * @return 客服日报列表
     */
    @Override
    @Operation(summary = "获取客服日报统计信息（条件+分页）")
    @GetMapping(value = "/customerService/day/statistic/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Tag(name = "客服")
    public JsonVO<PageDTO<CustomerServiceDayStatisticVO>> queryCustomerServiceDayStatisticList(
        @Valid CustomerServiceDayStatisticQuery query) {
        return JsonVO.success(customerServiceDayStatisticService.queryCustomerServiceDayStatistic(query));
    }

    /**
     * 导出客服日报
     * @param query 查询条件
     * @return Excel 文件字节流
     */
    @Override
    @Operation(summary = "导出客服日报统计信息")
    @GetMapping(value = "/customerService/day/statistic/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Tag(name = "客服")
    public ResponseEntity<byte[]> exportCustomerServiceDayStatisticList(@Valid CustomerServiceDayStatisticQuery query) {
        return customerServiceDayStatisticService.exportCustomerServiceDayStatistic(query);
    }

    /**
     * 查询外调车油卡比例
     * @param query
     * @return
     */
    @Override
    @Operation(summary = "获取外调比例统计信息（条件+分页）")
    @GetMapping(value = "/oil-card-rate", produces = MediaType.APPLICATION_JSON_VALUE)
    @SneakyThrows
    @Tag(name = "运营")
    public JsonVO<PageDTO<OilCardRateVO>> queryOilCardRate(@Valid OilCardRatePageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        PageDTO<OilCardRateVO> pageDTO = multiStatisticsService.statisticsOilCardRateInfo(query);
        return JsonVO.success(pageDTO);
    }

    /**
     * 导出外调车油卡比例表
     * @param query
     * @return
     */
    @Override
    @Operation(summary = "导出外调比例统计信息")
    @GetMapping(value = "/oil-card-rate/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @SneakyThrows
    @Tag(name = "运营")
    public ResponseEntity<byte[]> exportOilCardRate(@Valid OilCardRatePageQuery query){
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        //查询导出数据
        query.setPageIndex(1);
        query.setPageSize(-1);
        PageDTO<OilCardRateVO> pageDTO = multiStatisticsService.statisticsOilCardRateInfo(query);
        List<OilCardRateVO> rows = pageDTO.getRows();
        List<OilCardRateExportVO> exportVOList = rows
                .stream()
                .map(msMultiStatisticsConvertMapper::toExportVO)
                .toList();
        //获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export("外调车油卡比例", out, OilCardRateExportVO.class, exportVOList);
        byte[] excelData = out.toByteArray();
        //关闭资源
        out.close();
        //构建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders("外调车油卡比例.xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    /**
     * 统计车辆运单信息
     * @param query
     * @return
     */
    @Override
    @GetMapping(value = "/count-vehicle-waybill", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取车辆运单统计信息（条件+分页）")
    @Tag(name = "运营")
    public JsonVO<PageDTO<VehicleWaybillStatisticsVO>> countVehicleWaybill(@Valid VehicleWaybillStatisticsPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        PageDTO<VehicleWaybillStatisticsVO> pageDTO = multiStatisticsService.statisticsVehicleWaybillInfo(query);
        return JsonVO.success(pageDTO);
    }

    /**
     * 导出统计车辆运单信息
     * @param query
     * @return
     */
    @Override
    @Operation(summary = "导出车辆运单统计信息")
    @GetMapping(value = "/count-vehicle-waybill/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @SneakyThrows
    @Tag(name = "运营")
    public ResponseEntity<byte[]> exportVehicleWaybill(@Valid VehicleWaybillStatisticsPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        //1.查询导出数据
        query.setPageIndex(1);
        query.setPageSize(-1);
        PageDTO<VehicleWaybillStatisticsVO> pageDTO = multiStatisticsService.statisticsVehicleWaybillInfo(query);
        List<VehicleWaybillStatisticsVO> rows = pageDTO.getRows();
        List<VehicleWaybillStatisticsExportVO> exportVOList = rows.stream()
                .map(msMultiStatisticsConvertMapper::toExportVO)
                .toList();
        //2.获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export("车辆运单", out, VehicleWaybillStatisticsExportVO.class, exportVOList);
        byte[] excelData = out.toByteArray();
        //3.关闭资源
        out.close();
        //4.创建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders("车辆运单.xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    @Override
    @GetMapping(value = "/capital-flows/receivable", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取应收流水统计信息（条件+分页）")
    @Tag(name = "运营")
    public JsonVO<PageDTO<ReceiveFlowVO>> queryReceiveFlow(
            @ParameterObject @Valid @ModelAttribute CapitalFlowPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(capitalFlowService.queryReceiveFlow(query, user.getEnterpriseId()));
    }

    @Override
    @GetMapping(value = "/capital-flows/payable", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取应付流水统计信息（条件+分页）")
    @Tag(name = "运营")
    public JsonVO<PageDTO<PayFlowVO>> queryPayFlow(
            @ParameterObject @Valid @ModelAttribute CapitalFlowPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(capitalFlowService.queryPayFlow(query, user.getEnterpriseId()));
    }

    @Override
    @GetMapping(value = "/capital-flows/summary", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取资金流水汇总信息", description = "汇总符合日期条件的应收和应付已核销金额，无匹配记录时返回 0")
    @Tag(name = "运营")
    public JsonVO<CapitalFlowSummaryVO> queryCapitalFlowSummary(
            @ParameterObject @Valid @ModelAttribute CapitalFlowSummaryQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(capitalFlowService.queryCapitalFlowSummary(query, user.getEnterpriseId()));
    }

    /**
     * 查询客服每日的运单数量
     * @param query
     * @return
     */
    @Override
    @Operation(summary = "获取客服日推进统计信息（条件+分页）")
    @GetMapping(value = "/customer-waybill-count", produces = MediaType.APPLICATION_JSON_VALUE)
    @Tag(name = "客服")
    public JsonVO<PageDTO<CustomerWaybillCountVO>> queryCustomerWaybillCount(CustomerWaybillCountPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        PageDTO<CustomerWaybillCountVO> pageDTO = multiStatisticsService.statisticsCustomerWaybillCountInfo(query);
        return JsonVO.success(pageDTO);
    }

    /**
     * 导出客服每日的运单数量
     * @param query
     * @return
     */
    @Override
    @Operation(summary = "导出客服日推进统计信息")
    @GetMapping(value = "/customer-waybill-count/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @SneakyThrows
    @Tag(name = "客服")
    public ResponseEntity<byte[]> exportCustomerWaybillCount(CustomerWaybillCountPageQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        //1.查询导出数据
        PageDTO<CustomerWaybillCountVO> pageDTO = multiStatisticsService.statisticsCustomerWaybillCountInfo(query);
        List<CustomerWaybillCountVO> rows = pageDTO.getRows();
        List<CustomerWaybillCountExportVO> exportVOList = rows.stream()
                .map(msMultiStatisticsConvertMapper::toExportVO)
                .toList();
        //2.获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export("客服日推进", out, CustomerWaybillCountExportVO.class, exportVOList);
        byte[] excelData = out.toByteArray();
        //3.关闭资源
        out.close();
        //4.创建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders("客服日推进.xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }

    /**
     * <p>
     *     查询客户毛利明细
     * </p>
     * @param query 查询条件
     * @return 返回JSON形式的明细列表
     * version 1.0.0
     */
    @Override
    @Operation(summary = "获取客户毛利统计信息（条件+分页）",description = "分页查询后返回一个列表，展示每一行的信息")
    @GetMapping(value = "/customer-gross-profits", produces = MediaType.APPLICATION_JSON_VALUE)
    @Tag(name = "客户")
    public JsonVO<PageDTO<CustomerGrossProfitDetailsVO>> queryCustomerGrossProfitDetails(@Valid CustomerProfitQuery query) {
        // Service 返回 DTO，Controller 转成 VO（VO 字段与原型表格列一一对应）
        PageDTO<CustomerGrossProfitDetailsDTO> page = customerGrossProfitStatisticsService.queryCustomerGrossProfitPage(query);
        PageDTO<CustomerGrossProfitDetailsVO> result = new PageDTO<>();
        result.setPageIndex(page.getPageIndex());
        result.setPageSize(page.getPageSize());
        result.setTotal(page.getTotal());
        result.setPages(page.getPages());
        result.setRows(msCustomerGrossProfitMapper.toVOList(page.getRows()));
        return JsonVO.success(result);
    }

    /**
     * <p>
     *     查询客户毛利的合计
     * </p>
     * @param query 查询条件
     * @return 返回JSON形式的合计信息
     * version 1.0.0
     */
    @Override
    @Operation(summary = "获取客户毛利汇总信息",description = "汇总所有行，计算后返回毛利信息，返回0行时，默认值为0.0")
    @GetMapping(value = "/customer-gross-profits/summary", produces = MediaType.APPLICATION_JSON_VALUE)
    @Tag(name = "客户")
    public JsonVO<CustomerGrossProfitStatisticsVO> queryCustomerGrossProfitStatistics(@Valid CustomerProfitFilterQuery query) {
        return JsonVO.success(customerGrossProfitStatisticsService.queryCustomerGrossProfitStatistics(query));
    }

    /**
     * <p>
     *     导出Excel表
     * </p>
     * @param query 查询条件
     * @return 返回Excel表的下载地址
     * version 1.0.0
     */
    @Override
    @Operation(summary = "导出客户毛利统计信息",
            description = "按筛选条件导出客户毛利明细，不分页，返回 Excel 下载地址")
    @GetMapping(value = "/customer-gross-profits/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Tag(name = "客户")
    public ResponseEntity<byte[]> exportCustomerGrossProfitStatistics(CustomerProfitFilterQuery query) {
        // 1. 取全量数据（不分页）
        List<CustomerGrossProfitDetailsDTO> list = customerGrossProfitStatisticsService.queryCustomerGrossProfitList(query);
        // 2. DTO -> VO，VO 上带 @ExcelProperty，直接作为导出模型
        List<CustomerGrossProfitDetailsVO> rows = msCustomerGrossProfitMapper.toVOList(list);
        // 3. 写入内存中的 Excel
        ByteArrayOutputStream bos = new ByteArrayOutputStream();
        try {
            excelComponent.export("客户毛利", bos, CustomerGrossProfitDetailsVO.class, rows);
        } catch (IOException e) {
            return ResponseEntity.status(HttpStatus.INTERNAL_SERVER_ERROR).build();
        }
        byte[] data = bos.toByteArray();
        // 4. 下载响应头：前端会 decodeURIComponent，所以 filename 里放百分号编码的中文
        HttpHeaders headers = new HttpHeaders();
        headers.setContentType(MediaType.parseMediaType(XLSX_MEDIA_TYPE));
        String fileName = "客户毛利表.xlsx";
        String encodedFileName = URLEncoder.encode(fileName, StandardCharsets.UTF_8).replace("+", "%20");
        headers.set(HttpHeaders.CONTENT_DISPOSITION, "attachment;filename=\"" + encodedFileName + "\"");
        headers.setContentLength(data.length);
        return new ResponseEntity<>(data, headers, HttpStatus.OK);
    }

    @Resource
    CustomerServiceCostService customerServiceCostService;

    @Operation(summary = "获取客服成本统计信息(条件+分页)")
    @GetMapping(value = "customer-service/cost/query", produces = MediaType.APPLICATION_JSON_VALUE)
    @Override
    @Tag(name = "客服")
    public JsonVO<PageDTO<CustomerServiceCostVO>> queryCustomerServiceCost(@Valid customerServiceCostQuery query) {
        return customerServiceCostService.queryCustomerServiceCost(query);
    }

    @Operation(summary = "导出客服成本统计信息")
    @GetMapping(value = "customer-service/cost/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Override
    @Tag(name = "客服")
    public ResponseEntity<byte[]> exportCustomerServiceCostExcel(customerServiceCostQuery query) {
        return customerServiceCostService.exportCustomerServiceCostExcel(query);
    }

    /**
     * 分页查询销售日报表
     *
     * @param query 查询条件
     * @return 销售日报表分页数据
     */
    @Override
    @GetMapping(value = "/sale-daily-reports", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取销售日报统计信息（条件+分页）")
    @Tag(name = "销售")
    public JsonVO<PageDTO<SaleDayStatisticVO>> querySaleDayStatisticList(@Valid SaleDayStatisticQuery query) {
        return JsonVO.success(saleDayStatisticService.querySaleDayStatisticList(query));
    }

    /**
     * 导出销售日报表
     *
     * @param query    查询条件
     * @param response 响应对象
     */
    @Override
    @GetMapping(value = "/sale-daily-reports/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Operation(summary = "导出销售日报统计信息")
    @Tag(name = "销售")
    public ResponseEntity<byte[]> exportSaleDayStatisticList(SaleDayStatisticQuery query, HttpServletResponse response) {
        return saleDayStatisticService.exportSaleDayStatisticList(query);
    }

    /**
     * 分页查询销售收入成本明细表
     *
     * @param query 查询条件
     * @return 销售收入成本明细表分页数据
     */
    @Override
    @GetMapping(value = "/sale-revenue-cost-details", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取销售成本统计信息（条件+分页）")
    @Tag(name = "销售")
    public JsonVO<PageDTO<SaleAmountStatisticVO>> querySaleAmountStatisticList(@Valid SaleAmountQuery query) {
        return JsonVO.success(saleAmountStatisticService.querySaleAmountStatisticList(query));
    }

    /**
     * 导出销售收入成本明细表
     *
     * @param query    查询条件
     * @param response 响应对象
     */
    @Override
    @GetMapping(value = "/sale-revenue-cost-details/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Operation(summary = "导出销售成本统计信息")
    @Tag(name = "销售")
    public ResponseEntity<byte[]> exportSaleAmountStatisticList(SaleAmountQuery query, HttpServletResponse response) {
        return saleAmountStatisticService.exportSaleAmountStatisticList(query);
    }
    /**
     * 分页查询销售目标，每名员工对应一行月目标列表。
     */
    @Override
    @GetMapping(value = "/sale/query-sales-target", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取销售目标统计信息（条件+分页）",
            description = "通过URL参数传入year、employeeId、pageIndex、pageSize，企业范围由登录上下文确定。")
    @Tag(name = "销售")
    public JsonVO<PageDTO<SalesTargetVO>> querySalesTarget(
            @ParameterObject @Valid @ModelAttribute SalesTargetQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        try {
            return JsonVO.success(salesStatisticsService.queryTargets(user.getEnterpriseId(), query));
        } catch (IllegalArgumentException e) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), e.getMessage());
        }
    }

    /**
     * 分页查询销售应收统计。
     */
    @Override
    @GetMapping(value = "/sale/query-receive-amount", produces = MediaType.APPLICATION_JSON_VALUE)
    @Operation(summary = "获取销售应收统计信息（条件+分页）",
            description = "通过URL参数传入pageIndex、pageSize、filter.businessStartDate、filter.businessEndDate、filter.employeeIdList。日期按月份筛选；占比分母为筛选后的全部应收金额。")
    @Tag(name = "销售")
    public JsonVO<PageDTO<SalesReceiveVO>> querySalesReceive(
            @ParameterObject @Valid @ModelAttribute SalesReceiveQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        try {
            return JsonVO.success(salesStatisticsService.queryReceivables(user.getEnterpriseId(), query));
        } catch (IllegalArgumentException e) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), e.getMessage());
        }
    }

    /**
     * 导出同一筛选范围下的全部销售应收统计，不分页。
     */
    @Override
    @GetMapping(value = "/sale/export-receive-amount", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE)
    @Operation(summary = "导出销售应收统计信息",
            description = "通过URL参数传入businessStartDate、businessEndDate、employeeIdList。导出全部筛选结果，不分页；成功时返回Excel文件流，列为员工姓名、应收金额、应收占比(%)。")
    @Tag(name = "销售")
    public ResponseEntity<byte[]> exportSalesReceive(
            @ParameterObject @Valid @ModelAttribute SalesReceiveFilterDTO filter) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED).build();
        }
        try {
            byte[] content = salesStatisticsService.exportReceivables(user.getEnterpriseId(), filter);
            return ResponseEntity.ok().headers(HttpUtils.createHttpHeaders("销售应收统计.xlsx"))
                    .contentType(MediaType.parseMediaType(XLSX_MEDIA_TYPE)).body(content);
        } catch (IllegalArgumentException e) {
            throw new org.springframework.web.server.ResponseStatusException(HttpStatus.BAD_REQUEST, e.getMessage(), e);
        }
    }

    /**
     * 获取客户日报统计信息（条件+分页）
     * @param query 查询条件
     * @return 客户日报列表
     */
    @Override
    @Operation(summary = "获取客户日报统计信息（条件+分页）")
    @GetMapping(value = "/customerDaily/statistic/query", produces = MediaType.APPLICATION_JSON_VALUE) //
    @Tag(name = "客户")
    public JsonVO<PageDTO<CustomerDailyVO>> queryCustomerDailyList(@Valid CustomerDailyQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        PageDTO<CustomerDailyVO> pageDTO = multiStatisticsService.statisticsCustomerDailyInfo(query);
        return JsonVO.success(pageDTO);
    }

    /**
     * 导出客户日报
     * @param query 查询条件
     */
    @Override
    @Operation(summary = "导出客户日报统计信息")
    @GetMapping(value = "/customerDaily/statistic/export", produces = MediaType.APPLICATION_OCTET_STREAM_VALUE) //
    @Tag(name = "客户")
    @SneakyThrows
    public ResponseEntity<byte[]> exportCustomerDailyList(@Valid CustomerDailyQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if(user != null) {
            query.setEnterpriseId(user.getEnterpriseId());
        }
        //查询导出数据
        query.setPageIndex(1);
        query.setPageSize(-1);
        PageDTO<CustomerDailyVO> pageDTO = multiStatisticsService.statisticsCustomerDailyInfo(query);
        List<CustomerDailyVO> rows = pageDTO.getRows();
        List<CustomerDailyExportVO> exportVOList = rows
                .stream()
                .map(msMultiStatisticsConvertMapper::toExportVO)
                .toList();
        //获取输出流
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        excelComponent.export("客户日报", out, CustomerDailyExportVO.class, exportVOList);
        byte[] excelData = out.toByteArray();
        //关闭资源
        out.close();
        //构建响应头
        HttpHeaders headers = HttpUtils.createHttpHeaders("客户日报.xlsx");
        return new ResponseEntity<>(excelData, headers, HttpStatus.OK);
    }
}
