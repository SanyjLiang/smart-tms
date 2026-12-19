package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueAddDTO;
import com.zeroone.star.project.dto.j2.sm.dd.DictValueDTO;
import com.zeroone.star.project.j2.sm.dd.DictValueApis;
import com.zeroone.star.project.query.j2.sm.dd.DictValueNameQuery;
import com.zeroone.star.project.query.j2.sm.dd.DictValueQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueNameVO;
import com.zeroone.star.project.vo.j2.sm.dd.DictValueVO;
import com.zeroone.star.sysmanager.entity.TDictValue;
import com.zeroone.star.sysmanager.service.ITDictValueService;
import com.zeroone.star.sysmanager.service.impl.MsTDictValueMapper;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import io.swagger.v3.oas.annotations.tags.Tags;
import jakarta.annotation.Resource;
import lombok.extern.slf4j.Slf4j;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 字典-value表 前端控制器
 * </p>
 *
 * @author blue
 * @since 2026-11-18
 */
@RestController
@RequestMapping("/t-dict-value")
@Tag(name = "数据字典")
@Validated
@Slf4j
public class TDictValueController implements DictValueApis {

    @Resource
    public MsTDictValueMapper msTDictValueMapper;

    @Resource
    public ITDictValueService itDictValueService;

    @Override
    @Operation(summary = "获取字典名称列表")
    @GetMapping("/query-dict-value-name-list")
    public JsonVO<List<DictValueNameVO>> queryDictValueNameList(@Validated DictValueNameQuery dictValueNameQuery) {
        return JsonVO.success(itDictValueService.queryDictValueNameList(dictValueNameQuery));
    }

    @Override
    @Operation(summary = "获取字典列表(条件+分页)")
    @GetMapping("/query-dict-value-list")
    public JsonVO<PageDTO<DictValueVO>> queryDictValueList(@Validated DictValueQuery dictValueQuery) {
        return JsonVO.success(itDictValueService.queryDictValueList(dictValueQuery));
    }

    @Override
    @Operation(summary = "新增字典")
    @PostMapping("/add-dict-value")
    public JsonVO<Long> addDictValue(@Validated @RequestBody DictValueAddDTO dictValueAddDTO) {
        log.info("新增字典，dictValueAddDTO：{}", dictValueAddDTO);
        TDictValue tDictValue = msTDictValueMapper.dictValueAddDTOtoTDictValue(dictValueAddDTO);
        if(itDictValueService.add(tDictValue)) {
            return JsonVO.success(tDictValue.getDictValueId());
        }

        return JsonVO.fail("新增失败");

    }

    @Override
    @Operation(summary = "修改字典")
    @PutMapping("/modify-dict-value")
    public JsonVO<Long> modifyDictValue(@Validated @RequestBody DictValueDTO dictValueDTO) {
        log.info("修改字典，dictValueDTO：{}", dictValueDTO);
        if(itDictValueService.modifyDictValue(dictValueDTO)) {
            return JsonVO.success(dictValueDTO.getDictValueId());
        }
        return JsonVO.fail("修改失败");
    }

    @Override
    @Operation(summary = "删除字典")
    @DeleteMapping("/delete-dict-value/{dictKeyId}/{dictValueId}")
    public JsonVO<Long> deleteDictValue(@PathVariable Long dictKeyId, @PathVariable Long dictValueId) {
        log.info("删除字典，id：{}", dictValueId);
        if(itDictValueService.deleteDictValue(dictKeyId, dictValueId)) {
            return JsonVO.success(dictValueId);
        }
        return JsonVO.fail("删除失败");
    }
}
