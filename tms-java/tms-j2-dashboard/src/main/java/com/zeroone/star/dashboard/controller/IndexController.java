package com.zeroone.star.dashboard.controller;

import com.zeroone.star.project.j2.l.IndexApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.login.j2.CertificateExpireVO;
import com.zeroone.star.project.vo.login.j2.IndexOverviewVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 首页控制器（数字概览、证件过期分析）
 * </p>
 *
 * @author 你的名字
 * @since 2026-11-21
 */
@RestController
@Tag(name = "首页")
@Validated
public class IndexController implements IndexApis {

    @GetMapping("index/overview")
    @Operation(summary = "获取数字概览（司机/车辆/订单/运单数量）")
    @Override
    public JsonVO<IndexOverviewVO> queryOverview() {
        // TODO 待实现：统计司机、车辆、订单、运单数量
        return JsonVO.success(null);
    }

    @GetMapping("index/certificate-expire")
    @Operation(summary = "获取证件过期分析")
    @Override
    public JsonVO<CertificateExpireVO> queryCertificateExpire() {
        // TODO 待实现：按到期时间统计各区间数量
        return JsonVO.success(null);
    }
}
