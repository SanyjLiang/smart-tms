package com.zeroone.star.oilcard.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardAddDTO;
import com.zeroone.star.project.dto.j7.oil.oilm.OilCardModifyDTO;
import com.zeroone.star.project.j7.oil.oilm.OilCardApis;
import com.zeroone.star.project.query.j7.oil.oilm.OilCardQuery;
import com.zeroone.star.oilcard.service.IOilCardService;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.oil.oilm.MasterCardNoVO;
import com.zeroone.star.project.vo.j7.oil.oilm.OilCardVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RequestParam;
import org.springframework.web.bind.annotation.RestController;

import java.util.List;

/**
 * <p>
 * 描述：油卡管理控制器：油卡列表、新增、修改、删除、主卡编号列表
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@RestController
@RequestMapping("/oil-card")
@Tag(name = "油卡管理")
public class OilCardManageController {

    @Resource
    private IOilCardService oilCardManageService;

    @GetMapping("/page/query")
    @Operation(summary = "获取油卡列表（条件+分页）")
    public JsonVO<PageDTO<OilCardVO>> queryOilCardList(OilCardQuery query) {
        return JsonVO.success(oilCardManageService.getOilCardList(query));
    }

    @GetMapping("/master-card-no-list")
    @Operation(summary = "获取主卡编号列表", description = "用于添加副卡时选择对应的主卡")
    public JsonVO<List<MasterCardNoVO>> queryMasterCardNoList(
            @RequestParam(value = "enterpriseId", required = false) Long enterpriseId) {
        return JsonVO.success(oilCardManageService.queryMasterCardNoList(enterpriseId));
    }

    @PostMapping("/add")
    @Operation(summary = "新增油卡", description = "没有关联主卡时表示新增主卡，否则为副卡")
    public JsonVO<Long> addOilCard(@RequestBody OilCardAddDTO dto) {
        return JsonVO.success(oilCardManageService.addOilCard(dto));
    }

    @PutMapping("/modify")
    @Operation(summary = "修改油卡")
    public JsonVO<Void> modifyOilCard(@RequestBody OilCardModifyDTO dto) {
        oilCardManageService.updateOilCard(dto);
        return JsonVO.success(null);
    }

    @DeleteMapping("/delete")
    @Operation(summary = "删除油卡（支持批量）")
    public JsonVO<List<Long>> removeOilCard(@RequestParam("ids") List<Long> ids) {
        return JsonVO.success(oilCardManageService.deleteOilCard(ids));
    }
}
