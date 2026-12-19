package com.zeroone.star.j1.menu.controller;

import com.zeroone.star.j1.menu.service.MenuService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j1.menu.MenuAddDTO;
import com.zeroone.star.project.dto.j1.menu.MenuModifyDTO;
import com.zeroone.star.project.j1.menu.MenuApis;
import com.zeroone.star.project.query.j1.menu.MenuQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.menu.MenuDetailVO;
import com.zeroone.star.project.vo.j1.menu.MenuListVO;
import com.zeroone.star.project.vo.j1.menu.MenuNameTreeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 描述：菜单管理接口
 * </p>
 * @author eliauk
 */
@RestController
@RequestMapping("/menus")
@Tag(name = "系统设置-菜单管理", description = "菜单名称树、列表、详情及菜单增删改接口")
public class MenuController implements MenuApis {
    @Resource
    MenuService menuService;

    @Operation(summary = "获取菜单名称树")
    @GetMapping("/tree")
    @Override
    public JsonVO<List<MenuNameTreeVO>> queryMenuNameTree() {
        return JsonVO.success(menuService.queryMenuNameTree());
    }

    @Operation(summary = "获取菜单列表(条件+分页)")
    @GetMapping("/list")
    @Override
    public JsonVO<PageDTO<MenuListVO>> queryMenuList(MenuQuery menuQuery) {
        return JsonVO.success(menuService.queryMenuList(menuQuery));
    }

    @Operation(summary = "获取指定菜单详情")
    @GetMapping("/{menuId}")
    @Override
    public JsonVO<MenuDetailVO> queryMenuDetail(@PathVariable("menuId") Long menuId) {
        MenuDetailVO detailVO = menuService.queryMenuDetail(menuId);
        if(detailVO == null){
            return JsonVO.fail("菜单不存在");
        }
        return JsonVO.success(detailVO);
    }

    @Operation(summary = "新增菜单")
    @PostMapping
    @Override
    public JsonVO<String> addMenu(@Valid @RequestBody MenuAddDTO menuAddDTO) {
        return JsonVO.success(String.valueOf(menuService.addMenu(menuAddDTO)));
    }

    @Operation(summary = "修改菜单")
    @PutMapping
    @Override
    public JsonVO<String> modifyMenu(@Valid @RequestBody MenuModifyDTO menuModifyDTO) {
        return JsonVO.success(String.valueOf(menuService.modifyMenu(menuModifyDTO)));
    }

    @Operation(summary = "删除菜单")
    @DeleteMapping("/{menuId}")
    @Override
    public JsonVO<String> removeMenu(@PathVariable("menuId") Long menuId) {
        return JsonVO.success(String.valueOf(menuService.removeMenu(menuId)));
    }

}
