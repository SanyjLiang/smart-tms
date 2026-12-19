package com.zeroone.star.j9.transport.route.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.route.RoutePlanDTO;
import com.zeroone.star.project.dto.j9.route.RouteSaveDTO;
import com.zeroone.star.project.dto.j9.route.RouteUpdateDTO;
import com.zeroone.star.project.query.j9.route.RouteNameQuery;
import com.zeroone.star.project.query.j9.route.RoutePageQuery;
import com.zeroone.star.project.vo.j9.route.RouteDetailVO;
import com.zeroone.star.project.vo.j9.route.RouteListVO;
import com.zeroone.star.project.vo.j9.route.RouteNameVO;

import java.math.BigDecimal;
import java.util.List;

public interface RouteService {

    PageDTO<RouteListVO> queryRoutePage(RoutePageQuery query, Long enterpriseId);

    List<RouteNameVO> queryRouteNameList(RouteNameQuery query, Long enterpriseId);

    RouteDetailVO getRouteDetail(Long routeId, Long enterpriseId);

    BigDecimal countRouteDistance(RoutePlanDTO plan);

    Long saveRoute(RouteSaveDTO form, Long enterpriseId, Long userId, String username);

    boolean updateRoute(RouteUpdateDTO form, Long enterpriseId);
}
