package com.zeroone.star.project.j9.route;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j9.route.RoutePlanDTO;
import com.zeroone.star.project.dto.j9.route.RouteSaveDTO;
import com.zeroone.star.project.dto.j9.route.RouteUpdateDTO;
import com.zeroone.star.project.query.j9.route.RouteNameQuery;
import com.zeroone.star.project.query.j9.route.RoutePageQuery;
import com.zeroone.star.project.vo.j9.route.RouteDetailVO;
import com.zeroone.star.project.vo.j9.route.RouteListVO;
import com.zeroone.star.project.vo.j9.route.RouteNameVO;
import com.zeroone.star.project.vo.JsonVO;

import java.math.BigDecimal;
import java.util.List;

/**
 * 运输路线接口
 */
public interface RouteApis {

    /**
     * 获取路线名称列表，用于其他业务选择路线
     */
    JsonVO<List<RouteNameVO>> queryRouteNameList(RouteNameQuery query);

    /**
     * 获取路线列表（条件+分页）
     */
    JsonVO<PageDTO<RouteListVO>> queryRoutePage(RoutePageQuery query);

    /** 按运输路线 ID 查询详情，用于查看和编辑回填。 */
    JsonVO<RouteDetailVO> queryRouteDetail(Long transportRouteId);

    /** 计算整条路线的里程（千米）。 */
    JsonVO<BigDecimal> countRouteDistance(RoutePlanDTO plan);

    /** 新增运输路线，返回生成的路线 ID。 */
    JsonVO<Long> addRoute(RouteSaveDTO form);

    /** 修改表单指定的运输路线。 */
    JsonVO<Void> modifyRoute(RouteUpdateDTO form);
}
