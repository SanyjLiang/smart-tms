package com.zeroone.star.tmsShipper.controller.ContactShipperControllers;

import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactAddDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactDTO;
import com.zeroone.star.project.j5.shipper.ShipperManageApis.ContactShipperApis.ContectShipperApis_clrdja;
import com.zeroone.star.project.query.j5.shipper.clrdja.ContactPageQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.tmsShipper.service.ContactShipperServices.ContactService_clrdja;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.extern.slf4j.Slf4j;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.*;
/**
 * 联系人控制器类
 * @author clrdja
 * @date 2026/11/29
 *
 */
@RestController
@Slf4j
@Tag(name = "联系人信息")
public class ContactShipperController_clrdja implements ContectShipperApis_clrdja {
    @Autowired
    private ContactService_clrdja contactService_clrdja;
    @Autowired
    private UserHolder userHolder;

    @PostMapping("/add")
    @Operation(summary = "添加联系人", description = "添加联系人信息")
    @Parameter(name = "addDto", description = "添加联系人DTO")
    @Override
    public JsonVO<Long> addContact(@RequestBody ContactAddDTO addDto) {
        log.info("添加联系人", addDto.toString());
        Long contactId = contactService_clrdja.addContact(addDto);
        if (contactId == null) {
            return JsonVO.fail("添加失败,联系人已存在");
        }
        return JsonVO.success(contactId);
    }

    @PutMapping("/modify")
    @Operation(summary = "修改联系人", description = "修改联系人信息")
    @Parameter(name = "dto", description = "修改联系人DTO")
    @Override
    public JsonVO<String> modifyContact(@RequestBody ContactDTO dto) {
        log.info("修改联系人", dto.toString());
        Integer i = contactService_clrdja.modifyContact(dto);
        if (i <= 0) {
            return JsonVO.fail("修改失败,联系人不存在");
        }
        return JsonVO.success("修改成功");
    }
    @Parameter(name = "condition", description = "查询条件")
    @Operation(summary = "获取联系人列表", description = "获取联系人信息列表")
    @GetMapping("/queryAll")
    @Override
    public JsonVO<PageDTO<ContactDTO>> queryAll(ContactPageQuery pageQuery) {
        log.info("查询联系人列表", pageQuery.toString());
        PageDTO<ContactDTO> contactDTOPageDTO = null;
        try {
            contactDTOPageDTO = contactService_clrdja.queryAll(pageQuery);
        } catch (Exception e) {
            e.printStackTrace();
            log.error("获取联系人列表失败", e);
            return JsonVO.fail("获取联系人列表失败");
        }
        return JsonVO.success(contactDTOPageDTO);

    }
}
