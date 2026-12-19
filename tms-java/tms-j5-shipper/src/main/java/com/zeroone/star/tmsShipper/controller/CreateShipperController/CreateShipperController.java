package com.zeroone.star.tmsShipper.controller.CreateShipperController;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.project.dto.j5.shipper.zzh.ShipperAddDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j5.shipper.CreateShipper.CreateNewShipper;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.CreateShipperServices.CreateShipperService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.ConstraintViolation;
import jakarta.validation.Validator;
import org.springframework.http.MediaType;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestPart;
import org.springframework.web.bind.annotation.RestController;
import org.springframework.web.multipart.MultipartFile;
import org.springframework.util.StringUtils;

import java.util.List;
import java.util.Set;

@RestController
@Tag(name = "新建货主")
public class CreateShipperController implements CreateNewShipper {

    @Resource
    private CreateShipperService createShipperService;

    @Resource
    private Validator validator;

    @PostMapping(value = "/Shipper/addShipper", consumes = MediaType.MULTIPART_FORM_DATA_VALUE)
    @Operation(summary = "新增货主")
    @Override
    public JsonVO<Void> addShipper(
            @RequestPart("dto") String dtoJson,
            @RequestPart(value = "consignorImageFile", required = false) MultipartFile consignorImageFile,
            @RequestPart(value = "attachmentFiles", required = false) List<MultipartFile> attachmentFiles) {
        if (!StringUtils.hasText(dtoJson)) {
            return invalid("dto", "新增货主 JSON 不能为空");
        }

        ShipperAddDTO dto;
        try {
            dto = JSONUtil.toBean(ShipperAddRequestNormalizer.normalize(dtoJson), ShipperAddDTO.class);
        } catch (Exception e) {
            return invalid("dto", "新增货主 JSON 解析失败，请确认 dto 是 JSON 字符串");
        }
        if (dto == null) {
            return invalid("dto", "新增货主 JSON 解析结果为空");
        }

        // @RequestPart String 不会触发 Spring 的 @Valid，这里手动做 Bean Validation
        Set<ConstraintViolation<ShipperAddDTO>> violations = validator.validate(dto);
        if (!violations.isEmpty()) {
            ConstraintViolation<ShipperAddDTO> first = violations.iterator().next();
            String field = first.getPropertyPath().toString();
            String message = first.getMessage();
            if ("contacts".equals(field)) {
                message += "；contacts 必须放在 dto 的 JSON 字符串内，且为数组";
            }
            return invalid(field, message);
        }

        createShipperService.addShipper(dto, consignorImageFile, attachmentFiles);
        return JsonVO.success(null);
    }

    private JsonVO<Void> invalid(String field, String message) {
        return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "[" + field + "]" + message);
    }
}
