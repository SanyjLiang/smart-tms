package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaAddDTO;
import com.zeroone.star.project.dto.j2.sm.ar.AreaDTO;
import com.zeroone.star.project.j2.sm.ar.AreaApis;
import com.zeroone.star.project.query.j2.sm.ar.AreaQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaNodeVO;
import com.zeroone.star.project.vo.j2.sm.ar.AreaVO;
import com.zeroone.star.sysmanager.service.IAreaService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * 系统设置-地区管理控制器。
 *
 * @author aliaosha
 * @version 1.0.0
 */
@RestController
@RequestMapping("/area")
@Tag(name = "地区管理", description = "系统设置-地区管理接口")
public class AreaController implements AreaApis {

    private final IAreaService areaService;

    public AreaController(IAreaService areaService) {
        this.areaService = areaService;
    }

    /**
     * 获取指定地区下的子级地区名称列表。
     */
    @Override
    @GetMapping("/query-area-name-list")
    @Operation(
            summary = "获取指定地区子级地区名称列表",
            description = "parentCode为0时查询顶级地区，keyword支持地区名称、全称或编码搜索"
    )
    public JsonVO<List<AreaNodeVO>> queryAreaNameList(
            @RequestParam(defaultValue = "0") Long parentCode,
            @RequestParam(required = false) String keyword) {
        return JsonVO.success(areaService.queryAreaNameList(parentCode, keyword));
    }

    /**
     * 获取指定地区下的子级地区列表，支持条件查询和分页。
     */
    @Override
    @GetMapping("/query-area-list")
    @Operation(
            summary = "获取指定地区子级地区列表（条件+分页）",
            description = "根据父级编码查询子级地区，支持地区名称模糊查询和分页"
    )
    public JsonVO<PageDTO<AreaVO>> queryAreaList(@Valid AreaQuery query) {
        return JsonVO.success(areaService.queryAreaList(query));
    }

    /**
     * 新增地区。
     */
    @Override
    @PostMapping("/add-area")
    @Operation(
            summary = "添加地区",
            description = "parentCode为0时新增顶级地区，地区层级由后端自动计算，最多支持4级"
    )
    public JsonVO<Long> addArea(@RequestBody @Valid AreaAddDTO dto) {
        return JsonVO.success(areaService.addArea(dto));
    }

    /**
     * 修改地区基本信息。
     */
    @Override
    @PutMapping("/modify-area")
    @Operation(
            summary = "修改地区",
            description = "修改地区名称和地区全称，地区编码作为主键不允许修改"
    )
    public JsonVO<Long> modifyArea(@RequestBody @Valid AreaDTO dto) {
        return JsonVO.success(areaService.modifyArea(dto));
    }

    /**
     * 删除地区。
     */
    @Override
    @DeleteMapping("/delete-area/{areaCode}")
    @Operation(
            summary = "删除地区",
            description = "存在下级地区时不允许删除"
    )
    public JsonVO<Long> deleteArea(@PathVariable Long areaCode) {
        return JsonVO.success(areaService.deleteArea(areaCode));
    }
}
