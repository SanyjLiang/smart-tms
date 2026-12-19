package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuAddDTO;
import com.zeroone.star.project.dto.j2.sm.mm.MenuModifyDTO;
import com.zeroone.star.project.j2.sm.mm.MenuApis;
import com.zeroone.star.project.query.j2.sm.mm.MenuQuery;
import com.zeroone.star.project.vo.j2.sm.mm.MenuDetailVO;
import com.zeroone.star.project.vo.j2.sm.mm.MenuNameTreeVO;
import com.zeroone.star.project.vo.j2.sm.mm.MenuVO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.sysmanager.service.IMenuService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.validation.Valid;
import lombok.RequiredArgsConstructor;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PatchMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：菜单管理接口实现
 * @author 回到那时候
 * @version 1.0.0
 */
@RestController
@RequiredArgsConstructor
@Tag(name = "menu", description = "菜单管理接口")
public class MenuController implements MenuApis {

    private final IMenuService menuService;

    @Operation(summary = "获取菜单名称树")
    @GetMapping("query-menu-name-tree")
    @Override
    public JsonVO<List<MenuNameTreeVO>> queryMenuNameTree() {
        return JsonVO.success(menuService.queryMenuNameTree());
    }
    @Operation(summary = "获取菜单列表（条件+分页）")
    @GetMapping("query-menu-list")
    @Override
    public JsonVO<PageDTO<MenuVO>> queryMenuList(@Valid MenuQuery query) {
        return JsonVO.success(menuService.queryMenuList(query));
    }

    @Operation(summary = "获取指定菜单详情")
    @GetMapping("query-menu-detail/{menuId}")
    @Override
    public JsonVO<MenuDetailVO> queryMenuDetail(@PathVariable("menuId") Long menuId) {
        // 1. 调用 Service 查询
        MenuDetailVO detail = menuService.queryMenuDetail(menuId);

        // 2. 不存在时返回失败提示
        if (detail == null) {
            return JsonVO.fail("菜单不存在");
        }

        // 3. 成功时包装返回
        return JsonVO.success(detail);
    }

    @Operation(summary = "新增菜单", description = "提交菜单配置，成功后返回新增菜单的ID")
    @PostMapping("add-menu")
    @Override
    public JsonVO<Long> addMenu(@Valid @RequestBody MenuAddDTO dto) {
        return JsonVO.success(menuService.addMenu(dto));
    }

    @Operation(summary = "修改菜单", description = "PATCH局部修改：menuId必传；未提供字段保持原值，明确传null仅允许清空可空字段，0正常更新；成功返回菜单ID")
    @PatchMapping("modify-menu")
    @Override
    public JsonVO<Long> modifyMenu(@Valid @RequestBody MenuModifyDTO dto) {
        return JsonVO.success(menuService.modifyMenu(dto));
    }

    @Operation(summary = "删除菜单", description = "存在未删除的子菜单时拒绝删除；同一事务清理该菜单的角色、员工授权关系并执行逻辑删除，成功返回菜单ID")
    @DeleteMapping("remove-menu/{menuId}")
    @Override
    public JsonVO<Long> removeMenu(
            @Parameter(description = "待删除的菜单ID", required = true, example = "100")
            @PathVariable("menuId") Long menuId) {
        return JsonVO.success(menuService.removeMenu(menuId));
    }
}
