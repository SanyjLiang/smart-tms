package com.zeroone.star.tmsShipper.convert.clrdja;

import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactAddDTO;
import com.zeroone.star.project.dto.j5.shipper.clrdja.ContactDTO;
import com.zeroone.star.tmsShipper.entity.ShipperContact;
import org.mapstruct.Mapper;
/**
 * @author crdja
 * @date 2026/11/30
 */
@Mapper(componentModel = "spring",unmappedTargetPolicy = org.mapstruct.ReportingPolicy.IGNORE)
public interface MsShipperContactMapper {
    /**
     * ShipperContact转换为ContactDTO
     * @param shipperContact
     * @return
     */
    ContactDTO shipperContactToContactDTO(ShipperContact shipperContact);
    /**
     * ContactDTO转换为ShipperContact
     * @param contactDTO
     * @return
     */
    ShipperContact contactDTOToShipperContact(ContactDTO contactDTO);
    /**
     * ContactAddDTO转换为ShipperContact
     * @param contactAddDTO
     * @return
     */
    ShipperContact contactAddDTOToShipperContact(ContactAddDTO contactAddDTO);
}
