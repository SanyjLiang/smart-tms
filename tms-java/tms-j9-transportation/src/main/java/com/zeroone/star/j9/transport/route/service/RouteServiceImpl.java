package com.zeroone.star.j9.transport.route.service;

import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.core.toolkit.IdWorker;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.fasterxml.jackson.databind.JsonNode;
import com.zeroone.star.j9.transport.route.RouteMapper;
import com.zeroone.star.j9.transport.route.entity.TransportRouteDO;
import com.zeroone.star.j9.transport.route.entity.TransportRoutePathDO;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.route.RouteLocationDTO;
import com.zeroone.star.project.dto.j9.route.RoutePlanDTO;
import com.zeroone.star.project.dto.j9.route.RouteSaveDTO;
import com.zeroone.star.project.dto.j9.route.RouteUpdateDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.exception.BusinessException;
import com.zeroone.star.project.query.j9.route.RouteNameQuery;
import com.zeroone.star.project.query.j9.route.RoutePageQuery;
import com.zeroone.star.project.vo.j9.route.RouteDetailVO;
import com.zeroone.star.project.vo.j9.route.RouteListVO;
import com.zeroone.star.project.vo.j9.route.RouteNameVO;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.BeanUtils;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.http.client.SimpleClientHttpRequestFactory;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.client.RestClient;
import org.springframework.web.client.RestClientException;

import java.math.BigDecimal;
import java.math.RoundingMode;
import java.time.Duration;
import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.stream.Collectors;
import java.util.stream.Stream;

@Service
@RequiredArgsConstructor
public class RouteServiceImpl implements RouteService {

    private final RouteMapper routeMapper;
    private final RestClient baiduMapClient = createBaiduMapClient();

    @Value("${baidu.map.ak:}")
    private String baiduMapAk;

    @Override
    public PageDTO<RouteListVO> queryRoutePage(RoutePageQuery query, Long enterpriseId) {
        IPage<RouteListVO> page = routeMapper.selectRoutePage(
                new Page<>(query.getPageIndex(), query.getPageSize()), query, enterpriseId);
        return new PageDTO<>(page.getCurrent(), page.getSize(), page.getTotal(), page.getPages(), page.getRecords());
    }


    @Override
    public List<RouteNameVO> queryRouteNameList(RouteNameQuery query, Long enterpriseId) {
        return routeMapper.selectRouteNameList(query.getRouteType(), enterpriseId);
    }


    @Override
    public RouteDetailVO getRouteDetail(Long routeId, Long enterpriseId) {
        TransportRouteDO route = routeMapper.selectRouteDetail(routeId, enterpriseId);
        if (route == null) {
            return null;
        }

        RouteDetailVO detail = new RouteDetailVO();
        BeanUtils.copyProperties(route, detail, "pathList");
        List<RouteLocationDTO> locations = route.getPathList().stream().map(path -> {
            RouteLocationDTO location = new RouteLocationDTO();
            BeanUtils.copyProperties(path, location);
            return location;
        }).toList();
        detail.setPathList(locations);
        return detail;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public Long saveRoute(RouteSaveDTO form, Long enterpriseId, Long userId, String username) {
        TransportRouteDO route = new TransportRouteDO();
        BeanUtils.copyProperties(form, route, "transportRouteId");
        route.setTransportRouteId(IdWorker.getId(route));
        route.setEnterpriseId(enterpriseId);
        route.setCreateUserId(userId);
        route.setCreateUserName(username);
        route.setDisabledFlag(Boolean.TRUE.equals(form.getDisabledFlag()));
        route.setDeletedFlag(false);
        if (routeMapper.insert(route) != 1) {
            throw new BusinessException(ResultStatus.FAIL, "新增运输路线失败");
        }
        savePaths(route.getTransportRouteId(), form.getPathList());
        return route.getTransportRouteId();
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean updateRoute(RouteUpdateDTO form, Long enterpriseId) {
        Long routeId = form.getTransportRouteId();
        if (routeMapper.selectRouteIdForUpdate(routeId, enterpriseId) == null) {
            return false;
        }

        TransportRouteDO route = new TransportRouteDO();
        BeanUtils.copyProperties(form, route);
        route.setEnterpriseId(enterpriseId);
        routeMapper.updateRoute(route);
        routeMapper.deletePathsByRouteId(routeId);
        savePaths(routeId, form.getPathList());
        return true;
    }


    @Override
    public BigDecimal countRouteDistance(RoutePlanDTO plan) {
        if (!StringUtils.hasText(baiduMapAk)) {
            throw new BusinessException(ResultStatus.SERVER_ERROR, "路线地图服务未配置");
        }

        List<RouteLocationDTO> locations = plan.getPathList().stream()
                .sorted(Comparator.comparing(RouteLocationDTO::getType))
                .toList();
        Map<String, String> coordinates = new HashMap<>();
        String previous = null;
        long totalMeters = 0;
        for (RouteLocationDTO location : locations) {
            String address = Stream.of(location.getProvinceName(), location.getCityName(),
                            location.getDistrictName(), location.getAddress())
                    .filter(StringUtils::hasText)
                    .map(String::strip)
                    .collect(Collectors.joining());
            String current = coordinates.computeIfAbsent(address, this::getMapCoordinate);
            if (previous != null && !previous.equals(current)) {
                totalMeters = Math.addExact(totalMeters, countSegmentMeters(previous, current));
            }
            previous = current;
        }
        return BigDecimal.valueOf(totalMeters, 3).setScale(2, RoundingMode.HALF_UP);
    }

    private String getMapCoordinate(String address) {
        String error = "地图服务无法定位路线地点";
        JsonNode location = getMapResult("/geocoding/v3/?address={address}&output=json&ak={ak}",
                error, address, baiduMapAk).path("location");
        JsonNode latitude = location.path("lat");
        JsonNode longitude = location.path("lng");
        if (!latitude.isNumber() || !longitude.isNumber()) {
            throw new BusinessException(ResultStatus.SERVER_ERROR, error);
        }
        return latitude.decimalValue().stripTrailingZeros().toPlainString() + ","
                + longitude.decimalValue().stripTrailingZeros().toPlainString();
    }

    private long countSegmentMeters(String origin, String destination) {
        String error = "地图服务无法计算路段驾车距离";
        JsonNode distance = getMapResult("/directionlite/v1/driving?origin={origin}&destination={destination}&ak={ak}",
                error, origin, destination, baiduMapAk).path("routes").path(0).path("distance");
        if (!distance.isIntegralNumber() || !distance.canConvertToLong() || distance.longValue() < 0) {
            throw new BusinessException(ResultStatus.SERVER_ERROR, error);
        }
        return distance.longValue();
    }

    private JsonNode getMapResult(String uri, String error, Object... variables) {
        try {
            JsonNode response = baiduMapClient.get().uri(uri, variables).retrieve().body(JsonNode.class);
            if (response == null || response.path("status").asInt(-1) != 0
                    || !response.path("result").isObject()) {
                throw new BusinessException(ResultStatus.SERVER_ERROR, error);
            }
            return response.path("result");
        } catch (RestClientException ex) {
            throw new BusinessException(ResultStatus.SERVER_ERROR, error);
        }
    }

    private static RestClient createBaiduMapClient() {
        SimpleClientHttpRequestFactory requestFactory = new SimpleClientHttpRequestFactory();
        requestFactory.setConnectTimeout(Duration.ofSeconds(3));
        requestFactory.setReadTimeout(Duration.ofSeconds(5));
        return RestClient.builder()
                .baseUrl("https://api.map.baidu.com")
                .requestFactory(requestFactory)
                .build();
    }

    private void savePaths(Long routeId, List<RouteLocationDTO> locations) {
        List<TransportRoutePathDO> paths = new ArrayList<>(locations.size());
        for (RouteLocationDTO location : locations) {
            TransportRoutePathDO path = new TransportRoutePathDO();
            BeanUtils.copyProperties(location, path);
            // 地点表没有顺序列，按表单顺序生成地点主键。
            path.setTransportRoutePathId(IdWorker.getId(path));
            path.setTransportRouteId(routeId);
            paths.add(path);
        }
        if (routeMapper.insertPaths(paths) != paths.size()) {
            throw new BusinessException(ResultStatus.FAIL, "保存运输路线地点失败");
        }
    }
}
