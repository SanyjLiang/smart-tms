package com.zeroone.star.j8.transitcost.controller;

import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.j8.transitcost.mapper.TWaybillMapper;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.j8.transitcost.WaybillApis;
import com.zeroone.star.project.query.j8.transitcost.WaybillQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j8.transitcost.WaybillVO;
import jakarta.annotation.Resource;
import lombok.RequiredArgsConstructor;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：运单查询控制器（提交核算页的运单列表）
 * </p>
 * <p>只做只读查询，直接复用 TWaybillMapper 的联表分页查询，不再包一层 Service。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@RestController
@RequestMapping("/waybill")
@Validated
@RequiredArgsConstructor
public class WaybillController implements WaybillApis {

    private final TWaybillMapper waybillMapper;

    @Resource
    private UserHolder userHolder;

    @Override
    public JsonVO<PageDTO<WaybillVO>> queryWaybill(WaybillQuery query) {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getEnterpriseId() == null) {
            throw new IllegalStateException("未获取到登录用户信息，请重新登录");
        }
        // MyBatis-Plus 分页插件会把查询结果回填到 page 对象
        Page<WaybillVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        waybillMapper.selectWaybillPage(page, query, user.getEnterpriseId());
        return JsonVO.success(PageDTO.create(page));
    }
}
