package com.zeroone.star.j9.transport.route;

import com.zeroone.star.j9.transport.route.service.RouteService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.route.RoutePlanDTO;
import com.zeroone.star.project.dto.j9.route.RouteSaveDTO;
import com.zeroone.star.project.dto.j9.route.RouteUpdateDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j9.route.RouteApis;
import com.zeroone.star.project.query.j9.route.RouteNameQuery;
import com.zeroone.star.project.query.j9.route.RoutePageQuery;
import com.zeroone.star.project.vo.j9.route.RouteDetailVO;
import com.zeroone.star.project.vo.j9.route.RouteListVO;
import com.zeroone.star.project.vo.j9.route.RouteNameVO;
import com.zeroone.star.project.vo.JsonVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springdoc.core.annotations.ParameterObject;
import org.springframework.util.StringUtils;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import java.math.BigDecimal;
import java.util.List;

/**
 * 运输路线控制器
 * 提供路线名称列表、分页、详情、距离计算和维护接口。
 */
@RestController
@RequiredArgsConstructor
@Tag(name = "运输路线")
@RequestMapping("/route")
public class RouteController implements RouteApis {

    private final RouteService routeService;
    private final UserHolder userHolder;

    @Operation(summary = "获取路线名称列表",
            description = "用于其他业务选择路线，固定按路线类型过滤")
    @GetMapping("/name/list")
    @Override
    public JsonVO<List<RouteNameVO>> queryRouteNameList(@Valid @ParameterObject RouteNameQuery query) {
        UserDTO user = getRouteUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(routeService.queryRouteNameList(query, user.getEnterpriseId()));
    }

    @Operation(summary = "获取路线列表（条件+分页）",
            description = "列表只返回关键字段，完整数据通过详情接口获取")
    @GetMapping("/page")
    @Override
    public JsonVO<PageDTO<RouteListVO>> queryRoutePage(@Valid @ParameterObject RoutePageQuery query) {
        UserDTO user = getRouteUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(routeService.queryRoutePage(query, user.getEnterpriseId()));
    }

    @Operation(summary = "获取路线详情", description = "按路线 ID 查询表单回填数据")
    @GetMapping("/query-route-detail/{transportRouteId}")
    @Override
    public JsonVO<RouteDetailVO> queryRouteDetail(@PathVariable("transportRouteId") Long transportRouteId) {
        if (transportRouteId == null || transportRouteId <= 0) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "路线ID必须大于0");
        }
        UserDTO user = getRouteUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        RouteDetailVO detail = routeService.getRouteDetail(transportRouteId, user.getEnterpriseId());
        if (detail == null) {
            return JsonVO.fail("运输路线不存在");
        }
        return JsonVO.success(detail);
    }

    @Operation(summary = "距离计算", description = "按路线地点累计驾车里程（千米，保留两位小数）")
    @PostMapping("/count-route-distance")
    @Override
    public JsonVO<BigDecimal> countRouteDistance(@Valid @RequestBody RoutePlanDTO plan) {
        return JsonVO.success(routeService.countRouteDistance(plan));
    }

    @Operation(summary = "新增路线", description = "新增运输路线并返回路线 ID")
    @PostMapping("/add-route")
    @Override
    public JsonVO<Long> addRoute(@Valid @RequestBody RouteSaveDTO form) {
        UserDTO user = getRouteUser();
        if (user == null || user.getId() == null || !StringUtils.hasText(user.getUsername())) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        long userId;
        try {
            userId = Long.parseLong(user.getId());
        } catch (NumberFormatException ex) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        if (userId <= 0) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        return JsonVO.success(routeService.saveRoute(form, user.getEnterpriseId(), userId, user.getUsername()));
    }

    @Operation(summary = "修改路线", description = "按表单中的路线 ID 修改路线")
    @PutMapping("/modify-route")
    @Override
    public JsonVO<Void> modifyRoute(@Valid @RequestBody RouteUpdateDTO form) {
        UserDTO user = getRouteUser();
        if (user == null) {
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        if (!routeService.updateRoute(form, user.getEnterpriseId())) {
            return JsonVO.fail("运输路线不存在");
        }
        return JsonVO.success(null);
    }

    private UserDTO getRouteUser() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null || user.getEnterpriseId() <= 0) {
            return null;
        }
        return user;
    }
}
