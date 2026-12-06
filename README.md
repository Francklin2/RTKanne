# RTKanne
A Bluetooth RTK rover on a stick or box for blind people (Un rover RTK Bluetooth pour aveugles en boitier ou a fixer sur une canne)
English version below

![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Images/Canne.jpg)
![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Images/BlueRTK.jpg)
![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Images/BlueRTK1.jpg)

Les projets RTKanne et Blue RTK sont des rover RTK pour aveugles et malvoyants qui peuvent se fixer sur une canne (projet initial RTKanne) ou un boitier plus compact à mettre dans une pochette sur la poitrine avec le smartphone ou même dans une poche de ses vêtement (projet final Blue RTK),il peut fournir une précision de quelques centimètres a une application IOS ou Android. Le système est composé du ZED-X20P, un module bluetooth  ou un Bluetooth Xiao ESP32C3 (Ardusimple sur RTKANNE), une batterie interne avec son chargeur BMS USB-C et un régulateur 3,3 Volts Pololu. Un PCB de carte mère et un nouveau boitier on été développé par My Human Kit à Rennes afin de fiabiliser le boitier et simplifier sa fabrication (My Human Kit est un Fablab dédié au handicap).

Ce récepteur utilise le réseau NTRIP du réseau open source Centipede (centipede.fr) fonctionnant en France et dans certains pays d'Europe pour obtenir les corrections RTK (une connexion a internet via le smartphone est requise). 
La précision de position RTK ne permet de résoudre qu'une partie du problème de navigation et de guidage d'un aveugle, si on a bien une position précise, il faut en plus un logiciel de navigation qui soit adapté a ce niveau de précision, par exemple Google maps piéton valide un point de navigation alors que l'on est dans un rayon d'une dizaine de mètres de ce point, cette imprécision dans la carte de navigation et du trajet ne permet pas le guidage correct d'un aveugle même en RTK, il faut donc que le logiciel et le trajet de navigation soient adaptés pour tirer pleinement profit d'un positionnement précis. Pour l'instant seule l'application Sonarvision sur IOS propose des trajets précis au mètre prés  pour les aveugles et malvoyant grâce au VPS (visual positionning system) ou au récepteur RTK 

    Utilisation sur IOS
   L'application Sonarvision est disponible avec l'option RTK depuis mi 2025 avec de nouvelles fonctionnalités  afin de profiter pleinement des possibilités du RTK comme l'enregistrement de traces pour créer un parcours hors zone couvertes par le VPS ou sans passer par l'éditeur de trajets, l'application est disponible sur sonarvision.fr ou sur l'appstore. Pour tester le bon fonctionnement du Rover RTKanne, vous pouvez aussi utiliser SWmaps disponible sur l'apple store ou installer le code de Client Ntrip présent sur ce dépôt a l'aide de Xcode, il faut installer Xcode sur un Mac, charger et compiler le code de Client Ntrip, connecter l'iPhone en mode développeur au Mac pour créer cette application. Les paramètres Ntrip de centipede sont déjà configurés et on peut afficher les coordonnées de position, le nombre de satellites reçus, la précision de la position, l'état de la connexion a centipede.fr , ce code sert surtout à montrer comment le RTK peut etre ajouté à une application IOS.
   
[Video Guidage RTK avec l'application Sonarvision](https://youtu.be/zTxEzIDLCAY) 
   
      Utilisation sur Android
  Pour utiliser en rover RTKanne (Bluetooth classique Ardusimple)sur Android et que le smartphone et toutes les applications utilisent la position RTK, vous devrez installer et utiliser l'application Bluetooth GNSS qui se trouve sur le playstore. Pour que Bluetooth GNSS puisse remplacer la position donnée par le récepteur GPS du smartphone par celle donnée par le rover (fonction appelée "Mock Location") vous devrez  passer Android en mode développeur. Une fois Bluetooth GNSS paramètré avec la connexion bluetooth, la connexion au serveur Ntrip centipede.fr et le choix de la station (ou Moutpoint) la plus proche choisi (il y a une fonction pour choisir la plus proche automatiquement), vous lancez la connexion avec le bouton en bas a droite et la position RTK sera utilisée par toutes les applications qui seront lancées ensuite, mais il faut garder bluetooth GNSS en fond de tache. Ie Bluetooth BLE est en cours de développement sur Bluetooth GNSSce qui permettra d'utiliserBlie RTK,SWmaps est aussi disponible sur Android avec le BLE et dispose de l'option Mock location.


Pour ce projet, j'ai testé différents types de récepteurs GNSS pour trouver ceux qui fonctionnent bien pour cette utilisation, souvent dans des situations difficiles comme les canyons urbains ou les forêts. Le Ublox ZED-X20P est celui qui est le plus performant et que je recommande dans notre utilisation d'après mes tests, suivi du ZED-F9P dont la position est un peu moins robuste en condition difficile. Voici les récepteurs que j'ai pu tester sur le terrain:
 - Ublox ZED-X20P: récepteur triple fréquence L1 L2 L5, celui qui a une position RTK Fix la plus robuste et la plus rapide, il inclus la constellation Glonass il est compatible Galileo HAS depuis la mise à jour du firmware en version 2.10.
- Ublox ZED-F9P: Bonnes performances, pour une utilisation compatible avec le réseau Centipede, il vaut mieux choisir la version L1/L2 plutôt que L1/L5 comme le réseau centipede est majoritairement en L1/L2 (le L5 est plus robuste en ville mais moins répandu pour l'instant), il est aussi performant que le X20P en terrain découvert et peut être utilisé comme station de correction Ntrip si on en a pas a proximité. 
- les récepteurs avec IMU (centrale inertielle gyroscope/accéléromètre)comme le Ublox ZED-F9R ou le Navspark PX1175DR ne sont pas utilisables sur un piéton car il faut une installation fixe sur un châssis, on ne peut pas encore tirer parti de cette option en cas de perte de signal GNSS (tunnels etc)
- Navspark PX1122R: récepteur L1 L2, moins cher mais aussi peu moins sensible que les Ublox. Le prix de 50$ est attractif mais le port a 94$ est excessif, pas de port USB ce qui oblige a ressouder le câblage pour le configurer, le positionnement est correct.
- Bynav M10: je ne suis pas arrivé a l'utiliser car il fonctionne en 5 volts et le logiciel de configuration en ligne de commande limite utilisable et peu complet niveau options.
  Je n'ai pas testé les Unicom UM980 ni les Mosaic X5 lais ce sont des récepteur validés sur d'autres projets RTK.
   
   [Video COMPARE THE UBLOX ZED-F9P VS ZED-X20P](https://www.youtube.com/watch?v=RUgDCJcdhyc)
   
Le module Seeed studio Xiao ESP32C3 avec Bluetooth est une bonne alternative au Bluetooth BT+BLE Ardusimple si on n'utilise que IOS (ne ne se connecte pas encore a Bluetooth GNSS sur Android) il ne coute que 7 euros environ et fonctionne très bien. Il u a 2 versions du code: XIAO ESP32C3-BLE est optimisée pour les récepteurs Navspark tandis que la version XIAO ESP32C3-V2 est optimisée pour les récepteurs Ublox. 

L'antenne Beitian BT-560 est aussi une alternative moins couteuse à 34 euros, elle est de forme identique a celle de chez Ardusimple et offre des performances similaires. 



Voici la liste des pièces des différents projets, dans le GNSS store on a le choix pour le ZED-F9P entre les fréquences L1/L2 et L1/L5, le L1/L5 est censé être plus robuste en milieu urbain ou foret mais pour une meilleure compatibilité avec le réseau Centipede le L1 L2 est recommandé sauf si vous avez une station L1 L5 près de chez vous. 
On peut aussi choisir le ZED-X20P qui est en quadruple fréquences L1 L2 L5 L6, je recommande celui-ci, il est un peu plus cher mais offre une meilleure qualité de réception en pratique pour notre usage en milieu perturbé (proximité d'immeuble/foret) et plus de précision en mode DGPS/Galileo HAS si il y a une coupure de réseau NTRIP (zone blanches GSM)  

Composants du rover Blue RTK (Boitier plus petit pour poche ou pochette ventrale, avec les dernières évolutions du projet) Compter 420 euros environ en incluant l'impression 3D du boitier (environ 30 euros chez un imprimeur en ligne comme Tech3D) 

- Récepteur RTK L1/L2/L5 Ublox ZED-X20P de chez [GNSS Store](https://gnss.store/high-precision-rtk-gnss-modules/415-elt0421.html)  229,99 Euros HT/ 282 Euros TTC avec port
- Antenne L1 L2 L5 Beitian BT 560 performances similaires a la Ublox 34 Euros chez [Aliexpress](https://fr.aliexpress.com/item/32991527632.html) ATTENTION il faut bien choisir la BT560 dans le shop
- Module bluetooth Seeed Studio Xiao ESP32C3 7 Euros chez [Aliexpress](https://fr.aliexpress.com/item/1005007039705247.html)
- Batterie Lithium Huawei HB434666RBC 1S (4,2V) de 1500mAh pour une 8 heures environ d'autonomie, 18,90  euros [Les batteries du web](https://www.lesbatteriesduweb.fr/batterie-telephone-portable-pour-huawei-hb434666rbc-xml-5799_10491-1063348.html)
- Régulateur 3,3V Pololu S9V11F3S5C3 avec coupure d'alimentation a 3V afin de préserver la batterie d'une décharge excessive.( https://www.pololu.com/product/2873 ) 10,85 $
- BMS 1S 1A USB-C TP4056 pour la recharge de la batterie interne ( https://www.otronic.nl/fr/chargeur-de-batterie-lithium-18650-avec-usb-c-5v-1.html ) 1,49 Euros
- Interrupteur ON/OFF (https://www.ebay.fr/itm/251390016446) ou (https://www.aliexpress.com/item/1005001792406484.html) 
- Boitier imprimé 3D Blue RTK (version avec et sans PCB) 30 euros environ chez tech3dimpressions.fr
Pour elle montage des composants avec un PCB acheter en plus:
- PCB pour la version avec carte mère (plus simple à monter et plus fiable) 20,40 euros chez [Aisler](https://aisler.net/p/GPDCRTQV)
- Barrette mâle droit 2,54mm sécable 40pin (https://www.ebay.fr/itm/116002953919?var=416149221180)
- Connecteur JST XH 2,54mm avec cable silicone pour la batterie et l'interrupteur 1,76 euros chez [Aliexpress](https://fr.aliexpress.com/i/1005007169294004.html)
- 2 résistances 1/4W 100 K ohms tolérance 1% pour la lecture du niveau de la batterie environ 1,60 euros sur Ebay
- Visserie et rondelles pour le boitier, Philips m2x10mm tête fraisée + M2x5mm tête plate, rondelle plastique.
- Chargeur secteur USB-A 2000mAh chez [Aliexpress](https://fr.aliexpress.com/item/1005007473362111.html)
- Cable USB-C coude 50cm chez [Aliexpress](https://fr.aliexpress.com/item/1005012626094367.html)
- Pochette de transport pour le récepteur 4,50 euros chez [Aliexpress](https://fr.aliexpress.com/item/1005007138153972.html)


Composants du rover RTKanne compter environ 448 euros + 1 impression 3D (30/40 euros chez un imprimeur en ligne)

- Récepteur RTK L1/L2 Ublox ZED-F9P ou ZED-X20P https://gnss.store/zed-f9p-gnss-modules/273-200-elt0412.html#/61-gnss_module-l1_l2_zed_f9p 189,99 Euros HT
- Antenne L1 L2 L5 pour drones afin d'avoir une antenne de petite taille avec une bonne qualité de réception ( https://gnss.store/gnss-rtk-multiband-antennas/28-elt0014.html ) 69 Euros
- Module bluetooth  BT+BLE bridge Ardusimple, compatible Android et IOS ( https://fr.ardusimple.com/product/ble-bridge/ ) 66 Euros
- Batterie Lithium polymère 1S (4,2V) de 1500mAh pour une dizaine d'heures d'autonomie, une batterie de plus grande capacité est possible.[Les batteries du web](https://www.lesbatteriesduweb.fr/batterie-telephone-portable-pour-huawei-hb434666rbc-xml-5799_10491-1063348.html)
- Régulateur 3,3V Pololu S9V11F3S5C3 avec coupure d'alimentation a 3V afin de préserver la batterie d'une décharge excessive.( https://www.pololu.com/product/2873 ) 10,90 euros
- BMS 1S 1A USB-C TP4056 pour la recharge de la batterie interne ( https://www.otronic.nl/fr/chargeur-de-batterie-lithium-18650-avec-usb-c-5v-1.html ) 1,49 Euros
- Interrupteur ON/OFF ( https://www.ebay.fr/itm/251390016446 )
- Boitier imprimé 3D RTKanne pouvant se fixer sur une canne 

Ardusimple propose ussi des Kits RTK, comme ils sont dépourvu de batterie interne ils néccessitent un powerbank et sont plus encombrants mais plus simples a assembler (pas de soudure)
Composants du kit rover RTK2B Ardusimple (voir aussi sur leur site,le RTK3B basé sur le ZED-X20P)
 
 - Récepteur RTK L1/L2 Ublox ZED-F9P https://fr.ardusimple.com/product/simplertk2b/ 193 Euros
 - Module bluetooth  BT+BLE bridge Ardusimple, compatible Android et IOS  https://fr.ardusimple.com/product/ble-bridge/ 66 Euros
 - Boitier imprimé 3D https://fr.ardusimple.com/product/plastic-case-simplertk2b/ 49 Euros
 - Antenne multi fréquences pour drones afin d'avoir une antenne de petite taille avec une bonne qualité de réception https://fr.ardusimple.com/product/helical-antenna/ 99 Euros
 -  Manuel BT+BLE bridge pour le connecter au ZED-F9 https://fr.ardusimple.com/btble-bridge-hookup-guide/

   Kit Ardusimple RTK Handheld Surveyor, composants similaires au RTK2B mais livré en lot ce qui est moins cher que le kit RTK2B (livré non monté) Je n'ai pas monté ce kit mais on devrait pouvoir l'utiliser sans la poignée ou le support smartphone si l'on veut, on peut aussi utiliser un powerbank USB-C pour l'alimenter et économiser la batterie du téléphone.
   - https://fr.ardusimple.com/product/rtk-handheld-surveyor-kit/  399 euros
   - Manuel d'assemblage et mise en route avec SWmaps https://fr.ardusimple.com/user-manual-handheld-surveyor-kit/
   - Manuel de configuration U-center https://fr.ardusimple.com/how-to-configure-ublox-zed-f9p/

  Le positionnement RTK (real time kinematic) est un système qui utilise un récepteur mobile (le rover) et des stations (les bases, stations ou moutpoint) qui lui apportent les corrections de position nécessaire pour obtenir une précision pouvant aller jusqu'au centimètre. Pour obtenir une bonne précision il faut etre a moins de 40Km d'une base mais pour notre utilisation on peut aller jusqu'a 70Km, il faut donc une couverture complète du pays avec des stations de corrections et l'accès a ces services est payant par abonnement, depuis quelques années un réseau de stations open source et gratuit s'est développé grâce au agriculteurs: le réseau [centipede](https://docs.centipede.fr) , ce réseau permet de se connecter au stations via un client Ntrip, si il n'y a pas de station dans la région, on peut en construire une avec un faible cout (envirton 400 euros) et l'ajouter au réseau, ce qui a permit au réseau centipede de s'agrandir rapidement. Vous pourrez trouver toutes les informations pour construire et connecter sa base ou son rover sur [centipede.fr](https://docs.centipede.fr) . Le réseau centipede est composé a environ 90% de stations au fréquences L1/L2, il est donc préférable de choisir un récepteur RTK en L1/L2 plutôt que la version L1/L5, le ZED-X20P triple bande L1/L2/L5 un peu plus couteuse (229 euros HT contre 189 euros HT) mais a la qualité de réception et une précision plus robuste  

  
	
	Schéma de connexion ZED-X20P/ZED-F9P
    Le récepteur est connecté au module bluetooth par les connecteurs TX et RX en croisant les entrée/sortie TX>RX et RX>TX. Les 2 modules sont alimentés par la sortie 3,3volts du régulateur Pololu, celui ci est branché sur la sortie batterie du BMS via l'interrupteur. La batterie est aussi connectée au chargeur (BMS) USB-C. La batterie est logée dans le compartiment de l'autre coté du boitier.

Vous trouverez plus d'infos sur la configuration du récepteur dans le [Wiki](https://github.com/Francklin2/RTKanne/wiki) 


  ![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Images/Schema_GNSS-RTK.jpg)  

  ![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Images/Boitier-ouvert.jpg)


![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Images/BlueRTK-ouvert.jpg)





# RTKanne
A RTK rover on a stick for blind people

  The RTKanne project is an RTK rover for blind and visually impaired people that can be attached to a cane, providing centimeter-level accuracy to an Android or iOS application. The system consists of a Ublox ZED-F9R GNSS receiver, an Ardusimple Bluetooth module compatible with Android/iOS, an internal battery, and uses the open-source Centipede network (centipede.fr) in France and some European countries for RTK corrections (an internet connection via smartphone is required to connect to the centipede.fr server). On Android, the Bluetooth GNSS application available on the Play Store must be used for all Android applications to utilize RTK precision. On iOS, each application needs to be modified to use RTK. The Sonarvision guidance app for blind and visually impaired people will soon be available with an RTK version compatible with RTKanne. Currently, only SWmaps (which is not a guidance application) on iOS allows testing on iOS. A Ntrip client program in Swift is available here to display GPS coordinates and rover status for testing and to facilitate adaptation of other applications.
RTK position accuracy only solves part of the navigation and guidance problem for a blind person. While we have an accurate position, we also need navigation software adapted to this level of precision. For example, Google Maps pedestrian mode validates a navigation point when you are within a radius of about ten meters from that point. This imprecision in the navigation map does not allow for correct guidance of a blind person even with RTK. Therefore, the code and navigation plan must be adapted to fully benefit from accurate positioning. Currently, only the Sonarvision app on iOS has precise guidance to the nearest meter for blind and visually impaired people thanks to VPS (visual positioning system) and is in the process of adding RTK to its application.
Rover components:
 - Ublox ZED-F9R RTK receiver with inertial measurement unit, which compensates for reception losses in urban environments  ( https://gnss.store/zed-f9r-dead-reckoning-gnss-modules/134-elt0117.html )
 - Multi-frequency antenna for drones to have a small antenna with good reception quality ( https://gnss.store/gnss-rtk-multiband-antennas/28-elt0014.html )
 - Ardusimple BT+BLE bridge Bluetooth module, compatible with Android and iOS ( https://www.ardusimple.com/product/ble-bridge/ )
 - 1S (4.2V) 1500mAh Lithium Polymer battery for about ten hours of autonomy, a higher capacity battery is possible
 - Pololu S9V11F3S5C3 3.3V regulator with power cut-off at 3V to protect the battery from excessive discharge ( https://www.pololu.com/product/2873 )
 - TP4056 1S 1A USB-C BMS for internal battery charging ( https://www.otronic.nl/fr/chargeur-de-batterie-lithium-18650-avec-usb-c-5v-1.html )
 - ON/OFF switch ( https://www.ebay.fr/itm/251390016446 )
 - 3D printed case that can be attached to a cane or worn in an external pouch on the belt or arm

This project uses the Ublox ZED-F9R L1/L2 RTK GNSS receiver instead of the more common ZED-F9P because it also integrates an IMU (inertial measurement unit with gyroscope and accelerometer) to compensate for GPS signal losses in urban environments or under bridges/tunnels. Its accuracy is 2 meters of error over 100 meters during satellite signal loss while supporting movements and vibrations when attached to a cane. The receiver should be configured with the U-center software before it can be used with Bluetooth and applications.
RTK (real-time kinematic) positioning is a system that uses a mobile receiver (the rover) and stations (bases, stations, or mountpoints) that provide the necessary position corrections to achieve accuracy up to the centimeter level. For good accuracy, you need to be within 40km of a base, but for our use, we can go up to 70km. Therefore, complete country coverage with correction stations is needed, and access to these services is usually paid by subscription. In recent years, an open-source and free network of stations has been developed thanks to farmers: the centipede network. This network allows connection to stations via an Ntrip client. If there is no station in the region, one can be built at a low cost and added to the network, which has allowed the centipede network to expand rapidly. You can find all the information to build and connect your base or rover on centipede.fr.

Using on Android:
To use RTKanne as a rover on Android and have the smartphone and all applications use the RTK position, you will need to install and use the Bluetooth GNSS application from the Play Store. For Bluetooth GNSS to replace the position given by the smartphone's GPS receiver with that given by the rover (a function called "Mock Location"), you will need to put Android in developer mode. Once Bluetooth GNSS is set up with the Bluetooth connection, the connection to the centipede.fr Ntrip server, and the choice of the nearest station (or Mountpoint) selected (there is a function to choose the nearest automatically), you start the connection with the button at the bottom right, and the RTK position will be used by all applications launched afterwards, but you need to keep Bluetooth GNSS running in the background.

Using on iOS:
The Sonarvision application is currently in beta testing and should be available with the RTK option in april 2025. To test the proper functioning of the RTKanne Rover, you can use SWmaps available on the App Store or install the Ntrip Client code present in this repository using Xcode. You need to install Xcode on a Mac, load and compile the Ntrip Client code, connect the iPhone in developer mode to the Mac to create this application. The Ntrip parameters for centipede are already configured, and you can display position coordinates, the number of satellites received, position accuracy, and the connection status to centipede.fr.

Connection diagram:

 ![Github Logo](https://github.com/Francklin2/RTKanne/blob/main/Schema_GNSS-RTK.jpg) 

The receiver is connected to the Bluetooth module via the TX and RX connectors, crossing the input/output TX>RX and RX>TX. Both modules are powered by the 3.3-volt output of the Pololu regulator, which is connected to the battery output of the BMS via the switch. The battery is also connected to the USB-C charger (BMS). The battery is housed in the compartment on the other side of the case.

You can find more information on receiver configuration in the [Wiki](https://github.com/Francklin2/RTKanne/wiki) 
     
  
