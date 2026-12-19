package com.zeroone.star.oilcard.controller;

import com.zeroone.star.oilcard.entity.TEtc;
import com.zeroone.star.oilcard.service.MsEtcMapper;
import com.zeroone.star.oilcard.service.ITEtcService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmAddDTO;
import com.zeroone.star.project.dto.j7.oil.etcm.EtcmDTO;
import com.zeroone.star.project.j7.oil.etcm.EtcmApis;
import com.zeroone.star.project.query.j7.oil.etcm.EtcmQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmIdVO;
import com.zeroone.star.project.vo.j7.oil.etcm.EtcmVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import lombok.SneakyThrows;
import org.springframework.http.MediaType;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
import org.springframework.web.multipart.MultipartFile;

import java.util.List;
import java.util.stream.Collectors;

/**
 * <p>
 * ETC表 前端控制器
 * </p>
 *
 * @author hahaha
 * @since 2026-11-21
 */
@Tag(name = "ETC管理")
@RestController
@RequestMapping("/etc")
public class TEtcController implements EtcmApis {
    @Resource
    private ITEtcService service;
    @Resource
    private MsEtcMapper msMapper;
    @GetMapping("/query-page-list")
    @Operation(summary = "获取ETC列表（条件+分页）")
    @Override
    public JsonVO<PageDTO<EtcmVO>> queryEtcmList(EtcmQuery query) {
        PageDTO<EtcmVO> pageDTO = service.queryByPage(query);
        return JsonVO.success(pageDTO);
    }

    @GetMapping("/query-no-list")
    @Operation(summary = "获取ETC编号列表")
    @Override
    public JsonVO<List<EtcmIdVO>> queryEtcmIdList() {
        List<TEtc> etcIdList = service.list();
        List<EtcmIdVO> list = etcIdList.stream().map(e -> msMapper.TEtcToEtcmIdVO(e)).collect(Collectors.toList());
        return JsonVO.success(list);
    }

    @PostMapping("/add-etc")
    @Operation(summary = "新增ETC")
    @Override
    public JsonVO<Long> addEtcm(@Validated @RequestBody EtcmAddDTO dto) {
        System.out.println(dto);
        Long id = service.saveTEtc(dto);
        if (id != null) {
            return JsonVO.success(id);
        }
        return JsonVO.fail(null);
    }

    @PutMapping("/modify-etc")
    @Operation(summary = "修改ETC")
    @Override
    public JsonVO<Long> modifyEtcm(@Validated @RequestBody EtcmDTO dto) {
        Long id = service.updateTEtc(dto);
        if (id != null) {
            return JsonVO.success(id);
        }
        return JsonVO.fail(null);
    }
    @DeleteMapping("/delete-etc")
    @Operation(summary = "删除ETC")
    @Override
    public JsonVO<List<Long>> removeEtcm(@RequestParam("ids") List<Long> ids) {
        if (service.removeByIds(ids)) {
            return JsonVO.success(ids);
        }
        return JsonVO.fail(null);
    }
    @PostMapping(value = "/import-etc", consumes = MediaType.MULTIPART_FORM_DATA_VALUE)
    @ResponseBody
    @Operation(summary = "数据导入")
    @Parameter(name = "file", description = "报表文件", required = true,
            schema = @Schema(type = "string", format = "binary"))
    @SneakyThrows
    @Override
    public JsonVO<String> importExcel(MultipartFile file) {
        return JsonVO.success(service.importExcel(file));
    }
}
