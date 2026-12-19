package com.zeroone.star.tmsShipper.service.CreateShipperServices;

import com.zeroone.star.project.dto.j5.shipper.zzh.ShipperAddDTO;
import org.springframework.web.multipart.MultipartFile;

import java.util.List;

public interface CreateShipperService {
    /**
     * 新增货主（表单 + 可选文件）
     *
     * @param dto                 货主表单
     * @param consignorImageFile  营业执照图片（可选）
     * @param attachmentFiles     附件（可选，多个）
     */
    void addShipper(ShipperAddDTO dto,
                    MultipartFile consignorImageFile,
                    List<MultipartFile> attachmentFiles);
}
